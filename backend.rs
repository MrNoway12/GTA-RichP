#![cfg_attr(windows, windows_subsystem = "windows")]

mod ota;
mod game_detection;
mod game_reader;

use discord_rich_presence::{activity::{Activity, Assets, Timestamps}, DiscordIpc, DiscordIpcClient};
use serde::{Deserialize, Serialize};
use std::{
    fs,
    io::{BufRead, BufReader, Read, Write},
    net::{TcpListener, TcpStream, UdpSocket},
    path::PathBuf,
    process::Command,
    sync::{atomic::{AtomicBool, Ordering}, Arc, Mutex},
    thread,
    time::{Duration, Instant, SystemTime, UNIX_EPOCH},
};
use sysinfo::{Process, System};
use sha2::{Digest, Sha256};
use winreg::enums::HKEY_CURRENT_USER;
use winreg::RegKey;

const ADDRESS: &str = "127.0.0.1:39142";
const LANGUAGES: [&str; 7] = ["English", "Français", "Español", "Deutsch", "Русский", "中文", "日本語"];
static PRESENCE_ENABLED: AtomicBool = AtomicBool::new(true);
static CUSTOM_PRESENCE_ENABLED: AtomicBool = AtomicBool::new(true);
static TEQUILA_SETUP_REPORTED: AtomicBool = AtomicBool::new(false);
static TEQUILA_CONFLICT_REPORTED: AtomicBool = AtomicBool::new(false);
const TELEMETRY_ADDRESS: &str = "127.0.0.1:39143";
const TELEMETRY_PROTOCOL_VERSION: u32 = 1;
const DEFAULT_DETAILS: &str = "Playing Grand Theft Auto VI";
const DEFAULT_STATE: &str = "Exploring Leonida";
const DEFAULT_IMAGE_KEY: &str = "gta6";
const DEFAULT_IMAGE_TEXT: &str = "Grand Theft Auto VI";

#[derive(Deserialize, Clone)]
struct Settings {
    discord_application_id: String,
    process_names: Vec<String>,
    poll_interval_seconds: u64,
    details: String,
    state: String,
    large_image_key: String,
    large_image_text: String,
    #[serde(default = "default_true")]
    custom_presence_enabled: bool,
    #[serde(default = "default_true")]
    minimize_to_tray: bool,
    #[serde(default)]
    automatic_activity_enabled: bool,
    #[serde(default = "default_true")]
    show_map_area: bool,
    #[serde(default = "default_true")]
    show_vehicle_activity: bool,
    #[serde(default = "default_true")]
    show_mission_status: bool,
    #[serde(default)]
    custom_large_image_key: String,
    #[serde(default)]
    custom_small_image_key: String,
    #[serde(default)]
    custom_large_image_text: String,
    #[serde(default)]
    custom_small_image_text: String,
}
#[derive(Clone)]
struct PresenceConfig {
    details: String,
    state: String,
    large_image_key: String,
    small_image_key: String,
    large_image_text: String,
    small_image_text: String,
}
#[derive(Default, Clone, Serialize)]
struct BackendState {
    backend_protocol: u32,
    game_running: bool,
    discord_connected: bool,
    started_at: Option<i64>,
    message: String,
    presence_enabled: bool,
    custom_presence_enabled: bool,
    automatic_activity_enabled: bool,
    show_map_area: bool,
    show_vehicle_activity: bool,
    show_mission_status: bool,
    telemetry_connected: bool,
    telemetry_listener_available: bool,
    telemetry_status: String,
    language: usize,
    start_with_windows: bool,
    minimize_to_tray: bool,
    version: String,
    update_channel: String,
    installed_channel: String,
    details: String,
    state: String,
    large_image_key: String,
    small_image_key: String,
    large_image_text: String,
    small_image_text: String,
}
#[derive(Clone, Deserialize)]
struct GameTelemetry {
    protocol_version: u32,
    game_build: String,
    sequence: u64,
    timestamp_unix_ms: u64,
    game_running: bool,
    player_available: bool,
    area: Option<String>,
    in_vehicle: Option<bool>,
    vehicle: Option<String>,
    mission_active: Option<bool>,
    mission: Option<String>,
}
#[derive(Deserialize)]
struct Request {
    command: String,
    value: Option<serde_json::Value>,
}

fn default_true() -> bool { true }

fn app_dir() -> Result<PathBuf, String> {
    std::env::current_exe().map_err(|e| e.to_string())?
        .parent().map(PathBuf::from).ok_or_else(|| "Missing application directory".into())
}
fn settings_path() -> Result<PathBuf, String> { Ok(app_dir()?.join("config/settings.json")) }
fn load_settings() -> Result<Settings, String> {
    let raw = fs::read_to_string(settings_path()?).map_err(|e| e.to_string())?;
    serde_json::from_str(&raw).map_err(|e| e.to_string())
}
fn valid_release_channel(value: &str) -> Option<&'static str> {
    match value.trim() {
        "stable" => Some("stable"),
        "beta" => Some("beta"),
        "alpha" => Some("alpha"),
        _ => None,
    }
}

fn legacy_channel_from_version(version: &str) -> Option<&'static str> {
    let version = version.trim().strip_prefix('v').unwrap_or(version.trim());
    if version.contains("-alpha.") { Some("alpha") }
    else if version.contains("-beta.") || version.contains("-rc.") { Some("beta") }
    else if version.contains("-hf") || version.contains("-hotfix") { Some("stable") }
    else { None }
}

fn resolve_installed_channel(marker: Option<&str>, compile_time: Option<&str>, version: &str, legacy_preference: Option<&str>) -> String {
    marker.and_then(valid_release_channel)
        .or_else(|| compile_time.and_then(valid_release_channel))
        .or_else(|| legacy_channel_from_version(version))
        // Older Beta builds sometimes had a plain Cargo version and no package
        // marker. Keep this final compatibility fallback, but never let it
        // override a known Stable hotfix version such as v0.5.3-hf1.
        .or_else(|| if legacy_preference == Some("beta") { Some("beta") } else { None })
        .unwrap_or("stable")
        .to_string()
}

fn installed_channel() -> String {
    let marker = app_dir().ok()
        .and_then(|dir| fs::read_to_string(dir.join("release-channel.txt")).ok());
    let raw = fs::read_to_string(settings_path().unwrap_or_default()).unwrap_or_default();
    let value: serde_json::Value = serde_json::from_str(&raw).unwrap_or_default();
    let configured = value.get("update_channel").and_then(|x| x.as_str());
    resolve_installed_channel(
        marker.as_deref(),
        option_env!("APP_RELEASE_CHANNEL"),
        env!("CARGO_PKG_VERSION"),
        configured,
    )
}
fn alpha_opt_in_enabled() -> bool {
    let raw = fs::read_to_string(settings_path().unwrap_or_default()).unwrap_or_default();
    let value: serde_json::Value = serde_json::from_str(&raw).unwrap_or_default();
    value.get("alpha_opt_in").and_then(|v| v.as_bool()).unwrap_or(false)
}
fn read_preferences() -> (usize, bool, String, bool) {
    let raw = fs::read_to_string(settings_path().unwrap_or_default()).unwrap_or_default();
    let value: serde_json::Value = serde_json::from_str(&raw).unwrap_or_default();
    let language = value.get("language").and_then(|x| x.as_u64()).unwrap_or(0).min(6) as usize;
    let installed = installed_channel();
    let configured = value.get("update_channel").and_then(|x| x.as_str()).unwrap_or("");
    let channel = if installed == "alpha" && configured != "stable" { "alpha" }
        else if configured == "alpha" && alpha_opt_in_enabled() { "alpha" }
        else if configured == "stable" || configured == "beta" { configured }
        else if installed == "beta" { "beta" } else { "stable" }.to_string();
    let startup = RegKey::predef(HKEY_CURRENT_USER)
        .open_subkey("Software\\Microsoft\\Windows\\CurrentVersion\\Run")
        .and_then(|key| key.get_value::<String, _>("GTA RP by Sam")).is_ok();
    let minimize_to_tray = value.get("minimize_to_tray").and_then(|v| v.as_bool()).unwrap_or(true);
    (language, startup, channel, minimize_to_tray)
}
fn write_settings(mut update: impl FnMut(&mut serde_json::Value) -> Result<(), String>) -> Result<(), String> {
    let path = settings_path()?;
    let raw = fs::read_to_string(&path).map_err(|e| e.to_string())?;
    let mut value: serde_json::Value = serde_json::from_str(&raw).map_err(|e| e.to_string())?;
    update(&mut value)?;
    fs::write(path, serde_json::to_string_pretty(&value).map_err(|e| e.to_string())?)
        .map_err(|e| e.to_string())
}
fn reset_log_session() {
    if let Ok(path) = app_dir().map(|dir| dir.join("logs/backend.log")) {
        if let Some(parent) = path.parent() { let _ = fs::create_dir_all(parent); }
        // Each backend process owns a fresh log session. Do not mix events from
        // a previous launch into the current session shown by the UI.
        let _ = fs::File::create(path);
    }
}
fn log_event(message: &str) { log_event_level("INFO", message); }
fn log_warning(message: &str) { log_event_level("WARN", message); }
fn log_error(message: &str) { log_event_level("ERROR", message); }

fn log_event_level(level: &str, message: &str) {
    const MAX_LOG_BYTES: u64 = 1024 * 1024;
    if let Ok(path) = app_dir().map(|dir| dir.join("logs/backend.log")) {
        if let Some(parent) = path.parent() { let _ = fs::create_dir_all(parent); }
        if fs::metadata(&path).map(|meta| meta.len() >= MAX_LOG_BYTES).unwrap_or(false) {
            let previous = path.with_extension("log.1");
            let _ = fs::remove_file(&previous);
            let _ = fs::rename(&path, &previous);
        }
        if let Ok(mut file) = fs::OpenOptions::new().create(true).append(true).open(path) {
            let timestamp = SystemTime::now().duration_since(UNIX_EPOCH).unwrap_or_default().as_secs();
            let _ = writeln!(file, "[{timestamp}] [{level}] {message}");
        }
    }
}
fn validate_presence_values(details: &str, state: &str, large_image_key: &str, small_image_key: &str, large_image_text: &str, small_image_text: &str) -> Result<(), String> {
    if details.trim().is_empty() || state.trim().is_empty() { return Err("Details and State cannot be empty.".into()); }
    if details.chars().count() > 128 || state.chars().count() > 128 { return Err("Details and State must each be 128 characters or fewer.".into()); }
    if large_image_key.chars().count() > 256 || small_image_key.chars().count() > 256 { return Err("Image asset keys must be 256 characters or fewer.".into()); }
    if large_image_text.chars().count() > 128 || small_image_text.chars().count() > 128 { return Err("Image hover text must be 128 characters or fewer.".into()); }
    Ok(())
}
fn save_custom_text(details: &str, state: &str) -> Result<(), String> {
    write_settings(|value| {
        value["details"] = serde_json::Value::from(details);
        value["state"] = serde_json::Value::from(state);
        Ok(())
    })
}
fn list_discord_assets(application_id: &str) -> Result<serde_json::Value, String> {
    if application_id.trim().is_empty() || !application_id.chars().all(|c| c.is_ascii_digit()) {
        return Err("The Discord application ID in config/settings.json is invalid.".into());
    }
    let url = format!("https://discord.com/api/v10/oauth2/applications/{application_id}/assets");
    let response = ureq::get(&url)
        .set("User-Agent", "GTA-RichP/0.5")
        .call()
        .map_err(|error| format!("Could not retrieve Discord image assets: {error}. You can still enter an asset key manually."))?;
    let body = response.into_string()
        .map_err(|error| format!("Could not read Discord's asset response: {error}. You can still enter an asset key manually."))?;
    let mut parsed = parse_discord_assets(&body)?;
    if let Some(assets) = parsed.get_mut("assets").and_then(|value| value.as_array_mut()) {
        for asset in assets {
            let id = asset.get("id").and_then(|value| value.as_str())
                .map(str::to_string)
                .or_else(|| asset.get("id").and_then(|value| value.as_u64()).map(|value| value.to_string()));
            if let Some(id) = id {
                asset["image_url"] = serde_json::Value::from(
                    format!("https://cdn.discordapp.com/app-assets/{application_id}/{id}.png?size=256")
                );
            }
        }
    }
    Ok(parsed)
}

fn parse_discord_assets(body: &str) -> Result<serde_json::Value, String> {
    let payload: serde_json::Value = serde_json::from_str(body)
        .map_err(|error| format!("Discord returned an unreadable asset list: {error}. You can still enter an asset key manually."))?;
    let entries = payload.as_array()
        .or_else(|| payload.get("assets").and_then(|value| value.as_array()))
        .ok_or_else(|| "Discord returned an unexpected asset list. You can still enter an asset key manually.".to_string())?;
    let assets: Vec<serde_json::Value> = entries.iter().filter_map(|asset| {
        let name = asset.get("name").and_then(|value| value.as_str())
            .or_else(|| asset.get("key").and_then(|value| value.as_str()))?;
        let name = name.trim();
        if name.is_empty() { return None; }
        Some(serde_json::json!({
            "name": name,
            "id": asset.get("id").or_else(|| asset.get("asset_id")).cloned().unwrap_or(serde_json::Value::Null),
            "type": asset.get("type").or_else(|| asset.get("asset_type")).cloned().unwrap_or(serde_json::Value::Null)
        }))
    }).collect();
    Ok(serde_json::json!({"assets":assets,"count":assets.len()}))
}
#[cfg(test)]
mod beta6_asset_tests {
    use super::parse_discord_assets;

    #[test]
    fn parses_discord_asset_array() {
        let parsed = parse_discord_assets(r#"[{"id":"123","name":"city_view","type":1}]"#).unwrap();
        assert_eq!(parsed["count"], 1);
        assert_eq!(parsed["assets"][0]["name"], "city_view");
        assert_eq!(parsed["assets"][0]["id"], "123");
    }

    #[test]
    fn parses_wrapped_asset_array_and_legacy_key() {
        let parsed = parse_discord_assets(r#"{"assets":[{"asset_id":"456","key":"small_badge"}]}"#).unwrap();
        assert_eq!(parsed["count"], 1);
        assert_eq!(parsed["assets"][0]["name"], "small_badge");
        assert_eq!(parsed["assets"][0]["id"], "456");
    }

    #[test]
    fn ignores_entries_without_a_usable_name() {
        let parsed = parse_discord_assets(r#"[{"name":" "},{"id":"123"},{"name":"valid"}]"#).unwrap();
        assert_eq!(parsed["count"], 1);
        assert_eq!(parsed["assets"][0]["name"], "valid");
    }

    #[test]
    fn rejects_invalid_or_unexpected_payloads() {
        assert!(parse_discord_assets("not json").is_err());
        assert!(parse_discord_assets(r#"{"message":"unauthorized"}"#).is_err());
    }

    #[test]
    fn validates_presence_required_fields_and_character_limits() {
        assert!(super::validate_presence_values("Details", "State", "gta6", "", "", "").is_ok());
        assert!(super::validate_presence_values(" ", "State", "gta6", "", "", "").is_err());
        assert!(super::validate_presence_values("Details", "", "gta6", "", "", "").is_err());
        assert!(super::validate_presence_values(&"x".repeat(129), "State", "gta6", "", "", "").is_err());
        assert!(super::validate_presence_values("Details", "State", &"x".repeat(257), "", "", "").is_err());
        assert!(super::validate_presence_values("Details", "State", "gta6", "", &"x".repeat(129), "").is_err());
    }
}

fn read_profiles() -> Result<serde_json::Value, String> {
    let raw = fs::read_to_string(settings_path()?).map_err(|e| e.to_string())?;
    let value: serde_json::Value = serde_json::from_str(&raw).map_err(|e| e.to_string())?;
    Ok(value.get("custom_presence_profiles").cloned().unwrap_or_else(|| serde_json::json!([])))
}
fn save_channel(channel: &str) -> Result<(), String> {
    if !["stable", "beta", "alpha"].contains(&channel) { return Err("Invalid update channel.".into()); }
    if channel == "alpha" && installed_channel() != "alpha" { return Err("Joining Alpha requires the dedicated Alpha opt-in action.".into()); }
    let path = settings_path()?;
    let raw = fs::read_to_string(&path).map_err(|e| e.to_string())?;
    let mut value: serde_json::Value = serde_json::from_str(&raw).map_err(|e| e.to_string())?;
    value["update_channel"] = serde_json::Value::from(channel);
    fs::write(path, serde_json::to_string_pretty(&value).map_err(|e| e.to_string())?)
        .map_err(|e| e.to_string())
}
fn opt_in_alpha() -> Result<(), String> {
    if installed_channel() != "stable" { return Err("Only a Stable installation can opt into Alpha. Beta and Alpha installations cannot switch to Alpha.".into()); }
    let path = settings_path()?;
    let raw = fs::read_to_string(&path).map_err(|e| e.to_string())?;
    let mut value: serde_json::Value = serde_json::from_str(&raw).map_err(|e| e.to_string())?;
    value["update_channel"] = serde_json::Value::from("alpha");
    value["alpha_opt_in"] = serde_json::Value::from(true);
    fs::write(path, serde_json::to_string_pretty(&value).map_err(|e| e.to_string())?)
        .map_err(|e| e.to_string())
}
fn save_language(index: usize) -> Result<(), String> {
    if index > 6 { return Err("Invalid language selection.".into()); }
    let path = settings_path()?;
    let raw = fs::read_to_string(&path).map_err(|e| e.to_string())?;
    let mut value: serde_json::Value = serde_json::from_str(&raw).map_err(|e| e.to_string())?;
    value["language"] = serde_json::Value::from(index);
    fs::write(path, serde_json::to_string_pretty(&value).map_err(|e| e.to_string())?)
        .map_err(|e| e.to_string())
}
fn set_startup(enabled: bool) -> Result<(), String> {
    let exe = std::env::current_exe()
        .map_err(|e| format!("Cannot locate GTA RP executable: {e}"))?;
    let app = exe.parent().unwrap_or_else(|| std::path::Path::new(".")).join("GTA-RichP.exe");
    let run_key = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
    let hkcu = RegKey::predef(HKEY_CURRENT_USER);

    if enabled {
        if !app.is_file() {
            return Err(format!("Cannot enable Start with Windows because the application was not found: {}", app.display()));
        }
        let (key, _) = hkcu.create_subkey(run_key)
            .map_err(|e| format!("Cannot open the Windows startup registry key: {e}"))?;
        let command = format!("\"{}\"", app.display());
        key.set_value("GTA RP by Sam", &command)
            .map_err(|e| format!("Windows could not save the startup entry: {e}"))?;
    } else {
        match hkcu.open_subkey_with_flags(run_key, winreg::enums::KEY_SET_VALUE) {
            Ok(key) => match key.delete_value("GTA RP by Sam") {
                Ok(()) => {},
                Err(error) if error.kind() == std::io::ErrorKind::NotFound => {},
                Err(error) => return Err(format!("Windows could not remove the startup entry: {error}")),
            },
            Err(error) if error.kind() == std::io::ErrorKind::NotFound => {},
            Err(error) => return Err(format!("Cannot open the Windows startup registry key: {error}")),
        }
    }
    Ok(())
}
fn telemetry_text(value: &Option<String>, limit: usize) -> Option<String> {
    value.as_ref().map(|text| text.trim().chars().take(limit).collect::<String>())
        .filter(|text| !text.is_empty())
}
fn telemetry_is_fresh(snapshot: &GameTelemetry) -> bool {
    let now = SystemTime::now().duration_since(UNIX_EPOCH).unwrap_or_default().as_millis() as u64;
    snapshot.protocol_version == TELEMETRY_PROTOCOL_VERSION
        && !snapshot.game_build.trim().is_empty()
        && snapshot.game_build.len() <= 64
        && snapshot.sequence > 0
        && snapshot.timestamp_unix_ms <= now.saturating_add(5_000)
        && now.saturating_sub(snapshot.timestamp_unix_ms) <= 15_000
        && snapshot.game_running
        && snapshot.player_available
}
fn telemetry_receiver(state: Arc<Mutex<BackendState>>, telemetry: Arc<Mutex<Option<GameTelemetry>>>) {
    thread::spawn(move || {
        let socket = match UdpSocket::bind(TELEMETRY_ADDRESS) {
            Ok(socket) => socket,
            Err(error) => {
                log_warning(&format!("Game telemetry listener could not start on {TELEMETRY_ADDRESS}: {error}"));
                if let Ok(mut current) = state.lock() {
                    current.telemetry_status = "Telemetry listener unavailable".to_string();
                }
                return;
            }
        };
        log_event(&format!("Loopback game telemetry receiver ready on {TELEMETRY_ADDRESS} (UDP, protocol v{TELEMETRY_PROTOCOL_VERSION})."));
        if let Ok(mut current) = state.lock() { current.telemetry_listener_available = true; }
        let mut buffer = [0u8; 16 * 1024];
        loop {
            let (length, peer) = match socket.recv_from(&mut buffer) {
                Ok(value) => value,
                Err(error) => { log_warning(&format!("Telemetry datagram receive failed: {error}")); continue; }
            };
            if !peer.ip().is_loopback() {
                log_warning("Rejected telemetry datagram from a non-loopback source.");
                continue;
            }
            if length == 0 || length >= buffer.len() {
                log_warning("Rejected empty or oversized game telemetry datagram.");
                continue;
            }
            let snapshot: GameTelemetry = match serde_json::from_slice(&buffer[..length]) {
                Ok(snapshot) => snapshot,
                Err(error) => { log_warning(&format!("Rejected malformed game telemetry: {error}")); continue; }
            };
            if snapshot.protocol_version != TELEMETRY_PROTOCOL_VERSION
                || snapshot.game_build.trim().is_empty()
                || snapshot.game_build.len() > 64
                || snapshot.sequence == 0
            {
                log_warning("Rejected game telemetry with an unsupported protocol or invalid identity.");
                continue;
            }
            if let Ok(mut current) = telemetry.lock() {
                let newer = current.as_ref().map(|old| !telemetry_is_fresh(old) || snapshot.sequence > old.sequence).unwrap_or(true);
                if newer { *current = Some(snapshot); }
            }
        }
    });
}
fn automatic_presence(snapshot: &GameTelemetry, show_map_area: bool, show_vehicle_activity: bool, show_mission_status: bool) -> PresenceConfig {
    let mut parts: Vec<String> = Vec::new();
    if show_map_area {
        if let Some(area) = telemetry_text(&snapshot.area, 48) { parts.push(area); }
    }
    if show_vehicle_activity {
        if snapshot.in_vehicle == Some(true) {
            parts.push(telemetry_text(&snapshot.vehicle, 40).unwrap_or_else(|| "In a vehicle".to_string()));
        } else if snapshot.in_vehicle == Some(false) {
            parts.push("On foot".to_string());
        }
    }
    if show_mission_status && snapshot.mission_active == Some(true) {
        parts.push(telemetry_text(&snapshot.mission, 48).unwrap_or_else(|| "On a mission".to_string()));
    }
    let mut state = parts.join(" • ");
    if state.chars().count() > 128 { state = state.chars().take(128).collect(); }
    if state.is_empty() { state = DEFAULT_STATE.to_string(); }
    PresenceConfig {
        details: DEFAULT_DETAILS.to_string(),
        state,
        large_image_key: DEFAULT_IMAGE_KEY.to_string(),
        small_image_key: String::new(),
        large_image_text: DEFAULT_IMAGE_TEXT.to_string(),
        small_image_text: DEFAULT_IMAGE_TEXT.to_string(),
    }
}
fn sha256_file(path: &std::path::Path) -> Option<String> {
    let bytes = fs::read(path).ok()?;
    Some(Sha256::digest(&bytes).iter().map(|byte| format!("{byte:02x}")).collect())
}

fn path_is_reparse_point(path: &std::path::Path) -> bool {
    let Ok(metadata) = fs::symlink_metadata(path) else { return false; };
    if metadata.file_type().is_symlink() { return true; }
    #[cfg(windows)]
    {
        use std::os::windows::fs::MetadataExt;
        const FILE_ATTRIBUTE_REPARSE_POINT: u32 = 0x0400;
        if metadata.file_attributes() & FILE_ATTRIBUTE_REPARSE_POINT != 0 { return true; }
    }
    false
}

fn path_is_inside_game_folder(path: &std::path::Path) -> bool {
    let mut current = Some(path);
    while let Some(directory) = current {
        if directory.join("game_scarlett_master.exe").is_file() { return true; }
        current = directory.parent();
    }
    false
}

// Tequila loads native DLL/ASI mods from its own mods folder. RichP deploys
// only its two managed integration files; it never replaces an existing hook
// or re-enables a file the user disabled.
fn install_tequila_components(process: &Process) {
    let Some(executable) = process.exe() else { return; };
    let Some(runtime_dir) = executable.parent() else { return; };
    let package_dir = match app_dir() {
        Ok(dir) => dir.join("game-integration"),
        Err(_) => return,
    };
    let bundled_hook = package_dir.join("ViceHook.dll");
    let bundled_plugin = package_dir.join("GtaRichPTelemetry.asi");
    if !bundled_hook.is_file() || !bundled_plugin.is_file() { return; }

    if std::env::var("LARP_NO_MODS").map(|value| value.trim() == "1").unwrap_or(false) {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila's LARP_NO_MODS=1 setting disables native mods; RichP left the installation untouched.");
        }
        return;
    }
    let default_mods_dir = runtime_dir.join("mods");
    let mods_dir = std::env::var_os("LARP_MODS_DIR")
        .filter(|value| !value.is_empty())
        .map(|value| {
            let path = PathBuf::from(value);
            if path.is_absolute() { path } else { runtime_dir.join(path) }
        })
        .unwrap_or_else(|| default_mods_dir.clone());
    if path_is_inside_game_folder(&mods_dir) {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila's mods folder resolves inside the GTA VI game directory. RichP will not bypass Tequila's game-folder safety restriction.");
        }
        return;
    }
    if path_is_reparse_point(&mods_dir)
        || path_is_reparse_point(&mods_dir.join("disabled"))
        || path_is_reparse_point(&mods_dir.join("removed"))
    {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila's mods, disabled or removed folder is a link/junction. RichP will not write through it.");
        }
        return;
    }
    if mods_dir.join("all-off.txt").exists()
        || default_mods_dir.join("all-off.txt").exists()
    {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila's all-off.txt disables native mods; RichP left the installation untouched.");
        }
        return;
    }
    if let Err(error) = fs::create_dir_all(&mods_dir) {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning(&format!("Could not prepare Tequila's mods folder: {error}"));
        }
        return;
    }

    let disabled_dir = mods_dir.join("disabled");
    let default_disabled_dir = default_mods_dir.join("disabled");
    if path_is_reparse_point(&mods_dir)
        || path_is_reparse_point(&disabled_dir)
        || path_is_reparse_point(&mods_dir.join("removed"))
        || disabled_dir.join("ViceHook.dll").exists()
        || disabled_dir.join("GtaRichPTelemetry.asi").exists()
        || default_disabled_dir.join("ViceHook.dll").exists()
        || default_disabled_dir.join("GtaRichPTelemetry.asi").exists()
    {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila has its mods disabled or has disabled one of the RichP integration files; RichP will not re-enable it.");
        }
        return;
    }

    let hook_path = mods_dir.join("ViceHook.dll");
    if hook_path.with_extension("dll.off").exists() || hook_path.with_extension("dll.disabled").exists() {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("Tequila has ViceHook disabled; RichP will not re-enable it.");
        }
        return;
    }
    const VICEHOOK_036_SHA256: &str = "89f57942e101234732946901a0f1a494d11836335d24a78bf91e06b7d124819a";
    if hook_path.exists() {
        if sha256_file(&hook_path).as_deref() != Some(VICEHOOK_036_SHA256) {
            if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
                log_warning("A different ViceHook.dll is already installed in Tequila. RichP left it untouched and skipped its telemetry plugin to avoid a loader/API conflict.");
            }
            return;
        }
    } else if let Err(error) = fs::copy(&bundled_hook, &hook_path) {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning(&format!("Could not install RichP's bundled ViceHook runtime: {error}"));
        }
        return;
    }

    for name in ["LICENSE", "NOTICE.md"] {
        let source = package_dir.join(name);
        let destination = mods_dir.join(name);
        if source.is_file() && !destination.exists() {
            let _ = fs::copy(source, destination);
        }
    }

    let plugin_path = mods_dir.join("GtaRichPTelemetry.asi");
    if plugin_path.with_extension("asi.off").exists() || plugin_path.with_extension("asi.disabled").exists() {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning("GTA RichP's telemetry plugin is disabled in Tequila; RichP will not re-enable it.");
        }
        return;
    }
    if plugin_path.exists() {
        if sha256_file(&plugin_path) != sha256_file(&bundled_plugin) {
            if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
                log_warning("A different GTA RichP telemetry plugin file already exists in Tequila. RichP left it untouched and skipped this integration.");
            }
            return;
        }
    } else if let Err(error) = fs::copy(&bundled_plugin, &plugin_path) {
        if !TEQUILA_CONFLICT_REPORTED.swap(true, Ordering::Relaxed) {
            log_warning(&format!("Could not install GTA RichP's telemetry plugin: {error}"));
        }
        return;
    }
    if !TEQUILA_SETUP_REPORTED.swap(true, Ordering::Relaxed) {
        log_event(&format!("GTA RichP's in-process telemetry integration is installed in {}.", mods_dir.display()));
    }
}

fn tequila_integration_watcher() {
    thread::spawn(|| {
        let mut system = System::new();
        loop {
            system.refresh_processes();
            if let Some(process) = system.processes().values().find(|process| {
                process.name().eq_ignore_ascii_case("tequila.exe")
            }) {
                install_tequila_components(process);
            }
            thread::sleep(Duration::from_millis(500));
        }
    });
}

fn start_worker(cfg: Settings, state: Arc<Mutex<BackendState>>, presence: Arc<Mutex<PresenceConfig>>, telemetry: Arc<Mutex<Option<GameTelemetry>>>) {
    thread::spawn(move || {
        let mut sys = System::new();
        let mut rpc: Option<DiscordIpcClient> = None;
        let mut started_at: Option<i64> = None;
        let mut was_running = false;
        // Module enumeration and remote header reads are only needed when the
        // process changes or periodically to detect a game update/reload.
        // Avoid repeating the Windows probe on every Discord polling cycle.
        let mut cached_build_probe: Option<(u32, Instant, game_reader::BuildProbe)> = None;
        const BUILD_PROBE_REFRESH: Duration = Duration::from_secs(15);
        loop {
            sys.refresh_processes();
            // VODKA itself is not proof that GTA VI is running. Keep legacy
            // VODKA support through its in-game "Americas" window, while
            // configured GTA VI process names provide direct native detection.
            let configured_game_process = sys.processes().values().find(|process| {
                let name = process.name();
                !game_detection::is_vodka_process_name(name)
                    && !name.eq_ignore_ascii_case("tequila.exe")
                    && cfg.process_names.iter().any(|configured| {
                        !game_detection::is_vodka_process_name(configured)
                            && !configured.eq_ignore_ascii_case("tequila.exe")
                            && name.eq_ignore_ascii_case(configured)
                    })
            });
            let tequila_process = sys.processes().values().find(|process| {
                process.name().eq_ignore_ascii_case("tequila.exe")
            });
            let native_game_process = configured_game_process.or(tequila_process);
            let tequila_candidate = native_game_process
                .map(|process| process.name().eq_ignore_ascii_case("tequila.exe"))
                .unwrap_or(false);
            let build_probe = native_game_process.map(|process| {
                let pid = process.pid().as_u32();
                let refresh = cached_build_probe.as_ref()
                    .map(|(cached_pid, checked_at, probe)| {
                        *cached_pid != pid
                            || checked_at.elapsed() >= BUILD_PROBE_REFRESH
                            || (tequila_candidate && matches!(probe, &game_reader::BuildProbe::UnsupportedImage))
                    })
                    .unwrap_or(true);
                if refresh {
                    cached_build_probe = Some((pid, Instant::now(), game_reader::inspect_process(pid)));
                }
                cached_build_probe.as_ref().map(|(_, _, probe)| probe.clone())
                    .unwrap_or(game_reader::BuildProbe::ProcessUnavailable)
            });
            let native_process_running = if tequila_candidate {
                matches!(build_probe.as_ref(), Some(game_reader::BuildProbe::SupportedImage(_)))
            } else {
                native_game_process.is_some()
            };
            if !native_process_running {
                cached_build_probe = None;
            }
            let americas_window_running = game_detection::has_americas_game_window();
            let running = native_process_running || americas_window_running;
            if running && !was_running {
                started_at = Some(SystemTime::now().duration_since(UNIX_EPOCH).unwrap_or_default().as_secs() as i64);
                let source = if native_process_running { "native GTA VI process" } else { "Americas game window" };
                log_event(&format!("Game detected through {source}."));
            } else if !running && was_running {
                log_event("Game no longer detected.");
            }
            let enabled = PRESENCE_ENABLED.load(Ordering::Relaxed);
            let (custom_presence_enabled, automatic_activity_enabled, show_map_area, show_vehicle_activity, show_mission_status, telemetry_listener_available) =
                state.lock().map(|current| (current.custom_presence_enabled, current.automatic_activity_enabled,
                    current.show_map_area, current.show_vehicle_activity, current.show_mission_status, current.telemetry_listener_available))
                    .unwrap_or((cfg.custom_presence_enabled, cfg.automatic_activity_enabled, cfg.show_map_area, cfg.show_vehicle_activity, cfg.show_mission_status, false));
            let telemetry_snapshot = telemetry.lock().ok().and_then(|current| current.clone())
                .filter(telemetry_is_fresh);
            let current_presence = if custom_presence_enabled {
                presence.lock().map(|value| value.clone()).unwrap_or_else(|_| PresenceConfig {
                    details: cfg.details.clone(),
                    state: cfg.state.clone(),
                    large_image_key: if cfg.custom_large_image_key.trim().is_empty() { cfg.large_image_key.clone() } else { cfg.custom_large_image_key.clone() },
                    small_image_key: cfg.custom_small_image_key.clone(),
                    large_image_text: if cfg.custom_large_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_large_image_text.clone() },
                    small_image_text: if cfg.custom_small_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_small_image_text.clone() },
                })
            } else if automatic_activity_enabled {
                telemetry_snapshot.as_ref()
                    .map(|snapshot| automatic_presence(snapshot, show_map_area, show_vehicle_activity, show_mission_status))
                    .unwrap_or_else(|| PresenceConfig {
                        details: DEFAULT_DETAILS.to_string(),
                        state: DEFAULT_STATE.to_string(),
                        large_image_key: DEFAULT_IMAGE_KEY.to_string(),
                        small_image_key: String::new(),
                        large_image_text: DEFAULT_IMAGE_TEXT.to_string(),
                        small_image_text: DEFAULT_IMAGE_TEXT.to_string(),
                    })
            } else {
                PresenceConfig {
                    details: DEFAULT_DETAILS.to_string(),
                    state: DEFAULT_STATE.to_string(),
                    large_image_key: DEFAULT_IMAGE_KEY.to_string(),
                    small_image_key: String::new(),
                    large_image_text: DEFAULT_IMAGE_TEXT.to_string(),
                    small_image_text: DEFAULT_IMAGE_TEXT.to_string(),
                }
            };
            let mut connected = false;
            let message;
            if !enabled {
                if was_running || rpc.is_some() { log_event("Discord presence monitoring paused."); }
                if let Some(mut client) = rpc.take() { let _ = client.clear_activity(); let _ = client.close(); log_event("Disconnected from Discord IPC while presence was paused."); }
                message = "Presence paused".to_string();
            } else if running {
                if rpc.is_none() {
                    if let Ok(mut client) = DiscordIpcClient::new(&cfg.discord_application_id) {
                        if client.connect().is_ok() {
                            log_event("Connected to Discord IPC.");
                            rpc = Some(client);
                        } else {
                            log_warning("Discord IPC connection attempt failed.");
                        }
                    }
                }
                if let Some(client) = rpc.as_mut() {
                    // Only include image fields when the corresponding asset key is present.
                    // Sending empty image keys can cause Discord to reject an otherwise valid activity.
                    let mut activity = Activity::new()
                        .details(&current_presence.details)
                        .state(&current_presence.state)
                        .timestamps(Timestamps::new().start(started_at.unwrap_or(0)));
                    let has_large_image = !current_presence.large_image_key.trim().is_empty();
                    let has_small_image = !current_presence.small_image_key.trim().is_empty();
                    if has_large_image || has_small_image {
                        let mut assets = Assets::new();
                        if has_large_image {
                            assets = assets.large_image(&current_presence.large_image_key);
                            if !current_presence.large_image_text.trim().is_empty() {
                                assets = assets.large_text(&current_presence.large_image_text);
                            }
                        }
                        if has_small_image {
                            assets = assets.small_image(&current_presence.small_image_key);
                            if !current_presence.small_image_text.trim().is_empty() {
                                assets = assets.small_text(&current_presence.small_image_text);
                            }
                        }
                        activity = activity.assets(assets);
                    }
                    if let Err(error) = client.set_activity(activity) {
                        log_warning(&format!("Discord IPC activity update failed: {error}; reconnecting on the next poll."));
                        let _ = client.close();
                        rpc = None;
                    } else {
                        connected = true;
                    }
                }
                message = if connected { "Discord Rich Presence is live" } else { "Waiting for Discord desktop" }.to_string();
            } else {
                if let Some(mut client) = rpc.take() { let _ = client.clear_activity(); let _ = client.close(); log_event("Disconnected from Discord IPC because the game is no longer detected."); }
                started_at = None;
                message = "Waiting for GTA VI".to_string();
            }
            if let Ok(mut current) = state.lock() {
                if current.message != message { log_event(&message); }
                current.game_running = running;
                current.discord_connected = connected;
                current.started_at = started_at;
                current.message = message;
                current.presence_enabled = enabled;
                current.telemetry_connected = telemetry_snapshot.is_some();
                current.telemetry_status = if telemetry_snapshot.is_some() {
                    "Game telemetry connected".to_string()
                } else if automatic_activity_enabled {
                    match build_probe.as_ref() {
                        Some(game_reader::BuildProbe::SupportedImage(image)) =>
                            format!("GTA VI build image and PE64 headers validated ({image}); waiting for RichP in-process telemetry"),
                        Some(game_reader::BuildProbe::AccessDeniedOrProbeFailed(reason)) =>
                            format!("GTA VI detected; build identity probe unavailable: {reason}"),
                        Some(game_reader::BuildProbe::UnsupportedImage) if tequila_candidate =>
                            "Waiting for GTA VI to start inside Tequila".to_string(),
                        Some(game_reader::BuildProbe::UnsupportedImage) =>
                            "GTA VI detected, but its executable image does not match the supported build".to_string(),
                        Some(game_reader::BuildProbe::ProcessUnavailable) | None if native_process_running =>
                            "GTA VI detected; build identity is not yet available".to_string(),
                        _ if telemetry_listener_available =>
                            "Waiting for GTA RichP’s in-process telemetry bridge".to_string(),
                        _ => "Automatic activity is enabled; waiting for GTA VI".to_string(),
                    }
                } else {
                    "Automatic activity is disabled".to_string()
                };
            }
            was_running = running;
            // Keep Discord IPC owned by this worker while reacting promptly to pause/resume.
            for _ in 0..cfg.poll_interval_seconds.max(2).saturating_mul(10) {
                thread::sleep(Duration::from_millis(100));
                if PRESENCE_ENABLED.load(Ordering::Relaxed) != enabled { break; }
            }
        }
    });
}
fn install_update(tag: Option<&str>, allow_downgrade: bool, application_pid: u32) -> Result<String, String> {
    log_event(&format!("Preparing update installation{}.", tag.map(|value| format!(" for {value}")).unwrap_or_default()));
    let current_channel = installed_channel();
    let selected_channel = read_preferences().2;
    if current_channel == "alpha" && selected_channel == "beta" {
        return Err("Alpha installations can return to Stable, but cannot switch directly to Beta.".into());
    }
    if selected_channel == "alpha" && current_channel != "alpha" {
        if current_channel != "stable" || !alpha_opt_in_enabled() {
            return Err("Alpha updates require a deliberate opt-in from a Stable installation.".into());
        }
    }
    let release = match tag { Some(value) => ota::release_by_tag(value, &selected_channel)?, None => ota::latest_release(&selected_channel)? };
    log_event(&format!("Selected update package {}.", release.tag));
    if current_channel == "alpha" && selected_channel == "alpha" && !ota::is_newer(&release.tag, env!("CARGO_PKG_VERSION")) {
        return Err("Alpha installations can only install a newer Alpha build. Downgrades are disabled.".into());
    }
    let transitioning_to_alpha = current_channel == "stable" && selected_channel == "alpha" && alpha_opt_in_enabled();
    let returning_from_beta_to_stable = current_channel == "beta" && selected_channel == "stable"
        && ota::is_prerelease(env!("CARGO_PKG_VERSION"));
    let returning_from_alpha_to_stable = current_channel == "alpha" && selected_channel == "stable";
    if !allow_downgrade && !transitioning_to_alpha && !returning_from_beta_to_stable && !returning_from_alpha_to_stable
        && !ota::is_newer(&release.tag, env!("CARGO_PKG_VERSION"))
    {
        return Ok(format!("You are already using the latest version ({})", env!("CARGO_PKG_VERSION")));
    }
    let dir = app_dir()?;
    let archive = dir.join(format!(".gta-rp-update-{}.zip", release.tag.replace(|c: char| !c.is_ascii_alphanumeric(), "_")));
    log_event(&format!("Downloading update package {}.", release.tag));
    if let Err(error) = ota::download_verified(&release, &archive) {
        log_error(&format!("Update package {} failed download or SHA-256 verification: {error}", release.tag));
        return Err(error);
    }
    log_event(&format!("Downloaded and verified update package {}.", release.tag));
    let attempt = SystemTime::now().duration_since(UNIX_EPOCH).unwrap_or_default().as_nanos();
    let helper_dir = std::env::temp_dir().join(format!("gta-rp-updater-{}-{attempt}", std::process::id()));
    fs::create_dir(&helper_dir).map_err(|e| format!("Cannot create a unique updater folder: {e}"))?;
    let helper = helper_dir.join("gta-rp-updater.exe");
    // Always launch the updater shipped with the currently running application.
    // The target archive may contain an older helper (especially during a
    // downgrade), with an incompatible command-line protocol.
    let installed_helper = dir.join("gta-rp-updater.exe");
    if !installed_helper.is_file() {
        let _ = fs::remove_dir_all(&helper_dir);
        let error = format!(
            "The updater helper is missing from this installation: {}. Download and install v0.5.3 HF1 manually from GitHub before using in-app updates.",
            installed_helper.display()
        );
        log_error(&error);
        return Err(error);
    }
    if let Err(error) = fs::copy(&installed_helper, &helper) {
        let _ = fs::remove_dir_all(&helper_dir);
        let error = format!("Could not stage the current updater helper: {error}");
        log_error(&error);
        return Err(error);
    }
    log_event("Staged the updater helper from the current installation.");
    Command::new(&helper)
        .arg(std::process::id().to_string())
        .arg(application_pid.to_string())
        .arg(&dir)
        .arg(&archive)
        .spawn()
        .map_err(|e| { log_error(&format!("Could not start updater helper: {e}")); format!("Could not start updater helper at {}: {e}", helper.display()) })?;
    log_event(&format!("Updater helper launched for {}.", release.tag));
    Ok(format!("Installing {}. The application will restart automatically.", release.tag))
}
fn respond(stream: &mut TcpStream, result: Result<serde_json::Value, String>) {
    let payload = match result {
        Ok(value) => serde_json::json!({"ok":true,"data":value}),
        Err(error) => serde_json::json!({"ok":false,"error":error}),
    };
    if let Err(error) = writeln!(stream, "{}", payload).and_then(|_| stream.flush()) {
        log_warning(&format!("Could not send backend command response: {error}"));
    }
}
fn handle(mut stream: TcpStream, state: Arc<Mutex<BackendState>>, presence: Arc<Mutex<PresenceConfig>>) {
    let _ = stream.set_read_timeout(Some(Duration::from_secs(5)));
    let _ = stream.set_write_timeout(Some(Duration::from_secs(5)));
    let peer = stream.peer_addr().map(|value| value.to_string()).unwrap_or_else(|_| "unknown client".into());
    let cloned = match stream.try_clone() {
        Ok(v) => v,
        Err(error) => {
            log_warning(&format!("Could not prepare backend request from {peer}: {error}"));
            return;
        }
    };
    let mut line = String::new();
    match BufReader::new(cloned).read_line(&mut line) {
        Ok(0) => {
            log_warning(&format!("Backend client {peer} disconnected before sending a command."));
            return;
        }
        Ok(_) => {}
        Err(error) => {
            log_warning(&format!("Could not read backend request from {peer}: {error}"));
            return;
        }
    }
    let request: Request = match serde_json::from_str(&line) {
        Ok(v) => v, Err(e) => { log_warning(&format!("Rejected malformed client request: {e}")); respond(&mut stream, Err(format!("Invalid request: {e}"))); return; }
    };
    let command_name = request.command.clone();
    if command_name != "get_state" && command_name != "get_logs" {
        log_event(&format!("Handling backend command: {command_name}"));
    }
    let result = match request.command.as_str() {
        "get_state" => state.lock().map(|s| serde_json::to_value(&*s).unwrap_or_default()).map_err(|e| e.to_string()),
        "toggle_presence" => {
            let enabled = !PRESENCE_ENABLED.load(Ordering::Relaxed);
            PRESENCE_ENABLED.store(enabled, Ordering::Relaxed);
            if let Ok(mut current) = state.lock() { current.presence_enabled = enabled; }
            log_event(if enabled { "Discord presence resumed by user." } else { "Discord presence pause requested; clearing activity." });
            Ok(serde_json::json!({"presence_enabled":enabled}))
        }
        "set_automatic_activity" => {
            let values = request.value.as_ref().and_then(|value| value.as_object())
                .ok_or_else(|| "Automatic activity settings are missing.".to_string());
            values.and_then(|values| {
                let enabled = values.get("enabled").and_then(|value| value.as_bool())
                    .ok_or_else(|| "Automatic activity enabled value is missing.".to_string())?;
                let show_map_area = values.get("show_map_area").and_then(|value| value.as_bool())
                    .ok_or_else(|| "Map Area setting is missing.".to_string())?;
                let show_vehicle_activity = values.get("show_vehicle_activity").and_then(|value| value.as_bool())
                    .ok_or_else(|| "Vehicle Activity setting is missing.".to_string())?;
                let show_mission_status = values.get("show_mission_status").and_then(|value| value.as_bool())
                    .ok_or_else(|| "Mission Status setting is missing.".to_string())?;
                write_settings(|settings| {
                    settings["automatic_activity_enabled"] = serde_json::Value::from(enabled);
                    settings["show_map_area"] = serde_json::Value::from(show_map_area);
                    settings["show_vehicle_activity"] = serde_json::Value::from(show_vehicle_activity);
                    settings["show_mission_status"] = serde_json::Value::from(show_mission_status);
                    Ok(())
                })?;
                if let Ok(mut current) = state.lock() {
                    current.automatic_activity_enabled = enabled;
                    current.show_map_area = show_map_area;
                    current.show_vehicle_activity = show_vehicle_activity;
                    current.show_mission_status = show_mission_status;
                }
                log_event(if enabled { "Automatic game activity enabled." } else { "Automatic game activity disabled." });
                Ok(serde_json::json!({"automatic_activity_enabled":enabled,"show_map_area":show_map_area,
                    "show_vehicle_activity":show_vehicle_activity,"show_mission_status":show_mission_status}))
            })
        }
        "set_custom_presence_enabled" => {
            let enabled = request.value.as_ref().and_then(|value| value.as_bool())
                .ok_or_else(|| "Custom Presence setting must be true or false.".to_string());
            enabled.and_then(|enabled| {
                write_settings(|settings| {
                    settings["custom_presence_enabled"] = serde_json::Value::from(enabled);
                    Ok(())
                })?;
                CUSTOM_PRESENCE_ENABLED.store(enabled, Ordering::Relaxed);
                if let Ok(mut current) = state.lock() { current.custom_presence_enabled = enabled; }
                log_event(if enabled {
                    "Custom Presence customization enabled."
                } else {
                    "Custom Presence customization disabled; restoring original default Discord activity."
                });
                Ok(serde_json::json!({"custom_presence_enabled":enabled}))
            })
        }
        "reset_custom_presence" => {
            let details = "Playing Grand Theft Auto VI".to_string();
            let state_text = "Exploring Leonida".to_string();
            let large_image_key = "gta6".to_string();
            let large_image_text = "Grand Theft Auto VI".to_string();
            let small_image_text = "Grand Theft Auto VI".to_string();
            write_settings(|settings| {
                settings["details"] = serde_json::Value::from(details.clone());
                settings["state"] = serde_json::Value::from(state_text.clone());
                // Restore the canonical application assets as well as clearing overrides.
                // This repairs existing settings files where the base asset key was blank or stale.
                settings["large_image_key"] = serde_json::Value::from(large_image_key.clone());
                settings["large_image_text"] = serde_json::Value::from(large_image_text.clone());
                settings["custom_large_image_key"] = serde_json::Value::from("");
                settings["custom_small_image_key"] = serde_json::Value::from("");
                settings["custom_large_image_text"] = serde_json::Value::from("");
                settings["custom_small_image_text"] = serde_json::Value::from("");
                Ok(())
            }).map(|_| {
                if let Ok(mut current) = presence.lock() {
                    current.details = details.clone(); current.state = state_text.clone();
                    current.large_image_key = large_image_key.clone(); current.small_image_key.clear();
                    current.large_image_text = large_image_text.clone(); current.small_image_text = small_image_text.clone();
                }
                if let Ok(mut current) = state.lock() {
                    current.details = details.clone(); current.state = state_text.clone();
                    current.large_image_key = large_image_key.clone(); current.small_image_key.clear();
                    current.large_image_text = large_image_text.clone(); current.small_image_text = small_image_text.clone();
                }
                log_event("Custom presence settings restored to application defaults.");
                serde_json::json!({"details":details,"state":state_text,"large_image_key":large_image_key,
                    "small_image_key":"","large_image_text":large_image_text,"small_image_text":small_image_text})
            })
        }
        "set_custom_presence" => {
            let values = request.value.and_then(|value| value.as_object().cloned())
                .ok_or_else(|| "Custom presence values are missing.".to_string());
            values.and_then(|values| {
                let details = values.get("details").and_then(|value| value.as_str())
                    .ok_or_else(|| "Details text is missing.".to_string())?.trim().to_string();
                let state_text = values.get("state").and_then(|value| value.as_str())
                    .ok_or_else(|| "State text is missing.".to_string())?.trim().to_string();
                let large_image_key = values.get("large_image_key").and_then(|value| value.as_str())
                    .ok_or_else(|| "Main image asset key is missing.".to_string())?.trim().to_string();
                let small_image_key = values.get("small_image_key").and_then(|value| value.as_str()).unwrap_or("").trim().to_string();
                let large_image_text = values.get("large_image_text").and_then(|value| value.as_str()).unwrap_or("").trim().to_string();
                let small_image_text = values.get("small_image_text").and_then(|value| value.as_str()).unwrap_or("").trim().to_string();
                validate_presence_values(&details, &state_text, &large_image_key, &small_image_key, &large_image_text, &small_image_text)?;
                log_event("Received custom presence update request.");
                let effective_image_key = if large_image_key.is_empty() { load_settings()?.large_image_key } else { large_image_key.clone() };
                let mut current = presence.lock().map_err(|error| error.to_string())?;
                current.details = details.clone();
                current.state = state_text.clone();
                current.large_image_key = effective_image_key.clone();
                current.small_image_key = small_image_key.clone();
                current.large_image_text = if large_image_text.is_empty() { load_settings()?.large_image_text } else { large_image_text.clone() };
                current.small_image_text = if small_image_text.is_empty() { load_settings()?.large_image_text } else { small_image_text.clone() };
                drop(current);
                write_settings(|settings| {
                    settings["details"] = serde_json::Value::from(details.clone());
                    settings["state"] = serde_json::Value::from(state_text.clone());
                    settings["custom_large_image_key"] = serde_json::Value::from(large_image_key.clone());
                    settings["custom_small_image_key"] = serde_json::Value::from(small_image_key.clone());
                    settings["custom_large_image_text"] = serde_json::Value::from(large_image_text.clone());
                    settings["custom_small_image_text"] = serde_json::Value::from(small_image_text.clone());
                    Ok(())
                })?;
                log_event("Applied custom Discord presence text and main image.");
                if let Ok(mut current_state) = state.lock() {
                    current_state.details = details.clone();
                    current_state.state = state_text.clone();
                    current_state.large_image_key = effective_image_key;
                    current_state.small_image_key = small_image_key.clone();
                    current_state.large_image_text = if large_image_text.is_empty() { load_settings()?.large_image_text } else { large_image_text.clone() };
                    current_state.small_image_text = if small_image_text.is_empty() { load_settings()?.large_image_text } else { small_image_text.clone() };
                }
                Ok(serde_json::json!({"details":details,"state":state_text,"large_image_key":large_image_key,"small_image_key":small_image_key,"large_image_text":large_image_text,"small_image_text":small_image_text,"applied":true}))
            })
        }
        "list_discord_assets" => load_settings().and_then(|settings| {
            log_event("Refreshing Discord application image assets.");
            list_discord_assets(&settings.discord_application_id)
        }),
        "get_profiles" => read_profiles().map(|profiles| serde_json::json!({"profiles":profiles})),
        "save_profile" => {
            let value = request.value.unwrap_or(serde_json::Value::Null);
            let name = value.get("name").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let details = value.get("details").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let state_text = value.get("state").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let large_image_key = value.get("large_image_key").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let small_image_key = value.get("small_image_key").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let large_image_text = value.get("large_image_text").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            let small_image_text = value.get("small_image_text").and_then(|v| v.as_str()).unwrap_or("").trim().to_string();
            if name.is_empty() || name.chars().count() > 40 { Err("Profile name must contain 1 to 40 characters.".into()) }
            else if let Err(error) = validate_presence_values(&details, &state_text, &large_image_key, &small_image_key, &large_image_text, &small_image_text) { Err(error) }
            else {
                write_settings(|settings| {
                    if !settings["custom_presence_profiles"].is_array() {
                        settings["custom_presence_profiles"] = serde_json::json!([]);
                    }
                    let profiles = settings["custom_presence_profiles"].as_array_mut()
                        .ok_or_else(|| "Could not access saved profiles.".to_string())?;
                    profiles.retain(|p| p.get("name").and_then(|v| v.as_str()) != Some(name.as_str()));
                    profiles.push(serde_json::json!({"name":name,"details":details,"state":state_text,"large_image_key":large_image_key,"small_image_key":small_image_key,"large_image_text":large_image_text,"small_image_text":small_image_text}));
                    Ok(())
                }).map(|_| { log_event(&format!("Saved custom presence profile: {name}")); serde_json::json!({"saved":name}) })
            }
        },
        "delete_profile" => {
            let name = request.value.and_then(|v| v.as_str().map(str::to_string)).unwrap_or_default();
            write_settings(|settings| {
                if let Some(profiles) = settings["custom_presence_profiles"].as_array_mut() {
                    profiles.retain(|p| p.get("name").and_then(|v| v.as_str()) != Some(&name));
                }
                Ok(())
            }).map(|_| { log_event(&format!("Deleted custom presence profile: {name}")); serde_json::json!({"deleted":name}) })
        },
        "load_profile" => {
            let name = request.value.and_then(|v| v.as_str().map(str::to_string)).unwrap_or_default();
            read_profiles().and_then(|profiles| {
                let profile = profiles.as_array().and_then(|items| items.iter()
                    .find(|p| p.get("name").and_then(|v| v.as_str()) == Some(&name)))
                    .ok_or_else(|| "The selected profile could not be found.".to_string())?;
                let details = profile.get("details").and_then(|v| v.as_str()).unwrap_or("").to_string();
                let state_text = profile.get("state").and_then(|v| v.as_str()).unwrap_or("").to_string();
                let large_image_key = profile.get("large_image_key").and_then(|v| v.as_str()).unwrap_or("").to_string();
                let small_image_key = profile.get("small_image_key").and_then(|v| v.as_str()).unwrap_or("").to_string();
                let large_image_text = profile.get("large_image_text").and_then(|v| v.as_str()).unwrap_or("").to_string();
                let small_image_text = profile.get("small_image_text").and_then(|v| v.as_str()).unwrap_or("").to_string();
                save_custom_text(&details, &state_text)?;
                if let Ok(mut current) = presence.lock() { current.details = details.clone(); current.state = state_text.clone(); }
                if let Ok(mut current) = state.lock() { current.details = details.clone(); current.state = state_text.clone(); }
                log_event(&format!("Loaded custom presence profile: {name}"));
                Ok(serde_json::json!({"name":name,"details":details,"state":state_text,"large_image_key":large_image_key,"small_image_key":small_image_key,"large_image_text":large_image_text,"small_image_text":small_image_text}))
            })
        },
        "get_logs" => {
            app_dir().map(|dir| {
                let mut lines: Vec<String> = Vec::new();
                for name in ["backend.log", "updater.log"] {
                    if let Ok(contents) = fs::read_to_string(dir.join("logs").join(name)) {
                        lines.extend(contents.lines().map(str::to_string));
                    }
                }
                lines.sort_by_key(|line| {
                    line.split(']').next()
                        .and_then(|value| value.trim_start_matches('[').parse::<u64>().ok())
                        .unwrap_or_default()
                });
                let start = lines.len().saturating_sub(500);
                serde_json::json!({"lines":lines[start..].to_vec()})
            })
        },
        "set_language" => {
            let index = request.value.and_then(|v| v.as_u64()).ok_or_else(|| "Language index is missing.".to_string()).and_then(|v| usize::try_from(v).map_err(|e|e.to_string()));
            index.and_then(|i| save_language(i).map(|_| { if let Ok(mut s)=state.lock(){s.language=i;} serde_json::json!({"language":i,"name":LANGUAGES[i]}) }))
        }
        "set_minimize_to_tray" => {
            let enabled = request.value.and_then(|v| v.as_bool()).ok_or_else(|| "Minimize to system tray value is missing.".to_string());
            enabled.and_then(|value| write_settings(|settings| { settings["minimize_to_tray"] = serde_json::Value::from(value); Ok(()) })
                .map(|_| { if let Ok(mut current)=state.lock(){current.minimize_to_tray=value;} log_event(if value { "Closing the window will minimize GTA RichP to the system tray." } else { "Closing the window will exit GTA RichP." }); serde_json::json!({"minimize_to_tray":value}) }))
        }
        "set_startup" => {
            let enabled = request.value.and_then(|v| v.as_bool()).ok_or_else(|| "Startup value is missing.".to_string());
            enabled.and_then(|v| set_startup(v).map(|_| {if let Ok(mut s)=state.lock(){s.start_with_windows=v;}serde_json::json!({"start_with_windows":v})}))
        }
        "opt_in_alpha" => {
            opt_in_alpha().map(|_| {
                if let Ok(mut current) = state.lock() { current.update_channel = "alpha".into(); }
                log_warning("User deliberately opted into the experimental Alpha update channel.");
                serde_json::json!({"update_channel":"alpha","installed_channel":installed_channel()})
            })
        }
        "set_channel" => {
            let channel = request.value.and_then(|v| v.as_str().map(str::to_string))
                .ok_or_else(|| "Update channel is missing.".to_string());
            channel.and_then(|value| save_channel(&value).map(|_| {
                if let Ok(mut current)=state.lock(){current.update_channel=value.clone();}
                serde_json::json!({"update_channel":value})
            }))
        }
        "list_available_channels" => {
            ota::releases().map(|items| {
                let supported = |channel: &str| items.iter().any(|release|
                    ota::is_supported_release(&release.tag) && ota::matches_channel(&release.tag, channel));
                serde_json::json!({"stable":supported("stable"),"beta":supported("beta"),"alpha":supported("alpha")})
            })
        },
        "list_releases" => {
            let channel = state.lock().map(|s| s.update_channel.clone()).unwrap_or_else(|_| "stable".into());
            log_event(&format!("Checking GitHub release history for the {channel} channel."));
            ota::releases().map(|items| serde_json::json!({"releases":items.iter()
                .filter(|r| ota::is_supported_release(&r.tag) && ota::matches_channel(&r.tag, &channel))
                .map(|r| serde_json::json!({
                    "tag":r.tag,"name":r.name,"published_at":r.published_at,
                    "prerelease":r.tag.contains("-beta") || r.tag.contains("-alpha") || r.tag.contains("-rc"),
                     "channel":if ota::matches_channel(&r.tag, "alpha") { "alpha" } else if ota::matches_channel(&r.tag, "beta") { "beta" } else { "stable" }
                })).collect::<Vec<_>>()}))
        },
        "check_update" => {
            let channel=state.lock().map(|s|s.update_channel.clone()).unwrap_or_else(|_|"stable".into());
            log_event(&format!("Checking for updates on the {channel} channel."));
            ota::latest_release(&channel).map(|r| {
                log_event(&format!("Latest {channel} release is {}.", r.tag));
                serde_json::json!({
                "tag":r.tag,"name":r.name,"url":r.page_url,
                "available":ota::is_newer(&r.tag,env!("CARGO_PKG_VERSION"))
                    || (channel == "stable" && (installed_channel() == "beta" || installed_channel() == "alpha") && ota::is_prerelease(env!("CARGO_PKG_VERSION")))
                    || (channel == "alpha" && installed_channel() == "stable" && alpha_opt_in_enabled())
                })
            })
        }
        "install_update" => {
            let application_pid = request.value.as_ref().and_then(|value| value.as_u64())
                .and_then(|value| u32::try_from(value).ok())
                .ok_or_else(|| "Application process ID is missing or invalid.".to_string());
            application_pid.and_then(|pid| install_update(None, false, pid))
                .map(|message| serde_json::json!({"message":message}))
        },
        "install_version" => {
            let value = request.value.unwrap_or(serde_json::Value::Null);
            let tag = value.get("tag").and_then(|v| v.as_str()).map(str::to_string)
                .ok_or_else(|| "Version tag is missing.".to_string());
            let application_pid = value.get("application_pid").and_then(|v| v.as_u64())
                .and_then(|v| u32::try_from(v).ok())
                .ok_or_else(|| "Application process ID is missing or invalid.".to_string());
            tag.and_then(|tag| application_pid.map(|pid| (tag, pid)))
                .and_then(|(tag, pid)| install_update(Some(&tag), true, pid))
                .map(|message| serde_json::json!({"message":message}))
        },
        "shutdown" => { respond(&mut stream, Ok(serde_json::json!({"stopping":true}))); std::process::exit(0); }
        _ => Err("Unknown backend command.".into()),
    };
    if let Err(error) = &result {
        log_error(&format!("Backend command {command_name} failed: {error}"));
    }
    respond(&mut stream, result);
}
fn main() {
    if !std::env::args().any(|a| a == "--backend-service") { return; }
    reset_log_session();
    log_event("Backend service initialising.");
    let cfg = match load_settings() {
        Ok(v) => v,
        Err(error) => { log_error(&format!("Could not load backend settings: {error}")); return; }
    };
    log_event("Backend settings loaded successfully.");
    let (language, startup, channel, minimize_to_tray) = read_preferences();
    CUSTOM_PRESENCE_ENABLED.store(cfg.custom_presence_enabled, Ordering::Relaxed);
    let telemetry = Arc::new(Mutex::new(None::<GameTelemetry>));
    let presence = Arc::new(Mutex::new(PresenceConfig {
        details: cfg.details.clone(),
        state: cfg.state.clone(),
        large_image_key: if cfg.custom_large_image_key.trim().is_empty() { cfg.large_image_key.clone() } else { cfg.custom_large_image_key.clone() },
        small_image_key: cfg.custom_small_image_key.clone(),
        large_image_text: if cfg.custom_large_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_large_image_text.clone() },
        small_image_text: if cfg.custom_small_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_small_image_text.clone() },
    }));
    let state = Arc::new(Mutex::new(BackendState {
        backend_protocol: 2,
        presence_enabled: true, custom_presence_enabled: cfg.custom_presence_enabled,
        automatic_activity_enabled: cfg.automatic_activity_enabled,
        show_map_area: cfg.show_map_area, show_vehicle_activity: cfg.show_vehicle_activity,
        show_mission_status: cfg.show_mission_status,
        telemetry_status: "Waiting for GTA RichP’s in-process telemetry bridge".to_string(),
        language, start_with_windows: startup, minimize_to_tray,
        version: env!("CARGO_PKG_VERSION").to_string(), update_channel: channel.clone(), installed_channel: installed_channel(),
        details: cfg.details.clone(), state: cfg.state.clone(),
        large_image_key: if cfg.custom_large_image_key.trim().is_empty() { cfg.large_image_key.clone() } else { cfg.custom_large_image_key.clone() },
        small_image_key: cfg.custom_small_image_key.clone(),
        large_image_text: if cfg.custom_large_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_large_image_text.clone() },
        small_image_text: if cfg.custom_small_image_text.trim().is_empty() { cfg.large_image_text.clone() } else { cfg.custom_small_image_text.clone() },
        ..Default::default()
    }));
    log_event(&format!("Backend service started (version {}, installed channel {}, update channel {}).", env!("CARGO_PKG_VERSION"), installed_channel(), channel));
    tequila_integration_watcher();
    telemetry_receiver(state.clone(), telemetry.clone());
    start_worker(cfg, state.clone(), presence.clone(), telemetry);
    let listener = match TcpListener::bind(ADDRESS) {
        Ok(v) => v,
        Err(error) => { log_error(&format!("Could not bind local backend listener: {error}")); return; }
    };
    log_event(&format!("Backend command listener ready at {ADDRESS}."));
    for incoming in listener.incoming() {
        let stream = match incoming {
            Ok(stream) => stream,
            Err(error) => { log_warning(&format!("Incoming local client connection failed: {error}")); continue; }
        };
        let peer = stream.peer_addr().map(|value| value.to_string()).unwrap_or_else(|_| "unknown client".into());
        log_event(&format!("Accepted backend TCP connection from {peer}."));
        let shared = state.clone();
        let shared_presence = presence.clone();
        thread::spawn(move || handle(stream, shared, shared_presence));
    }
}

#[cfg(test)]
mod telemetry_tests {
    use super::{automatic_presence, telemetry_is_fresh, GameTelemetry};
    use std::time::{SystemTime, UNIX_EPOCH};

    fn sample() -> GameTelemetry {
        GameTelemetry {
            protocol_version: 1,
            game_build: "test-build".to_string(),
            sequence: 1,
            timestamp_unix_ms: SystemTime::now().duration_since(UNIX_EPOCH).unwrap().as_millis() as u64,
            game_running: true,
            player_available: true,
            area: Some("Vice City".to_string()),
            in_vehicle: Some(true),
            vehicle: Some("Sports car".to_string()),
            mission_active: Some(true),
            mission: Some("Story mission".to_string()),
        }
    }

    #[test]
    fn accepts_only_fresh_supported_game_snapshots() {
        let snapshot = sample();
        assert!(telemetry_is_fresh(&snapshot));
        let mut stale = sample();
        stale.timestamp_unix_ms = 1;
        assert!(!telemetry_is_fresh(&stale));
        let mut unsupported = sample();
        unsupported.protocol_version = 2;
        assert!(!telemetry_is_fresh(&unsupported));
        let mut unavailable = sample();
        unavailable.player_available = false;
        assert!(!telemetry_is_fresh(&unavailable));
    }

    #[test]
    fn rejects_future_timestamps_beyond_clock_skew_tolerance() {
        let mut snapshot = sample();
        snapshot.timestamp_unix_ms += 6_000;
        assert!(!telemetry_is_fresh(&snapshot));
    }

    #[test]
    fn rejects_invalid_build_identity_and_zero_sequence() {
        let mut blank_build = sample();
        blank_build.game_build = "   ".to_string();
        assert!(!telemetry_is_fresh(&blank_build));

        let mut oversized_build = sample();
        oversized_build.game_build = "x".repeat(65);
        assert!(!telemetry_is_fresh(&oversized_build));

        let mut zero_sequence = sample();
        zero_sequence.sequence = 0;
        assert!(!telemetry_is_fresh(&zero_sequence));
    }

    #[test]
    fn rejects_snapshots_when_game_or_player_is_unavailable() {
        let mut game_stopped = sample();
        game_stopped.game_running = false;
        assert!(!telemetry_is_fresh(&game_stopped));

        let mut player_unavailable = sample();
        player_unavailable.player_available = false;
        assert!(!telemetry_is_fresh(&player_unavailable));
    }

    #[test]
    fn automatic_presence_respects_independent_activity_options() {
        let snapshot = sample();
        let all = automatic_presence(&snapshot, true, true, true);
        assert!(all.state.contains("Vice City"));
        assert!(all.state.contains("Sports car"));
        assert!(all.state.contains("Story mission"));
        let map_only = automatic_presence(&snapshot, true, false, false);
        assert_eq!(map_only.state, "Vice City");
        let none = automatic_presence(&snapshot, false, false, false);
        assert_eq!(none.state, super::DEFAULT_STATE);
    }
}

#[cfg(test)]
mod release_channel_tests {
    use super::resolve_installed_channel;

    #[test]
    fn package_marker_is_authoritative_over_saved_update_preference() {
        assert_eq!(resolve_installed_channel(Some("stable"), None, "0.5.5", Some("beta")), "stable");
        assert_eq!(resolve_installed_channel(Some("beta"), None, "0.5.5", Some("stable")), "beta");
        assert_eq!(resolve_installed_channel(Some("alpha"), None, "0.5.5", Some("stable")), "alpha");
    }

    #[test]
    fn compile_time_channel_is_used_when_package_marker_is_missing() {
        assert_eq!(resolve_installed_channel(None, Some("stable"), "0.5.5", Some("beta")), "stable");
        assert_eq!(resolve_installed_channel(None, Some("beta"), "0.5.5", Some("stable")), "beta");
    }

    #[test]
    fn legacy_prerelease_and_hotfix_versions_are_classified_from_their_version() {
        assert_eq!(resolve_installed_channel(None, None, "0.5.5-alpha.1", Some("stable")), "alpha");
        assert_eq!(resolve_installed_channel(None, None, "0.5.0-beta.3", Some("stable")), "beta");
        assert_eq!(resolve_installed_channel(None, None, "0.5.0-rc.2", Some("stable")), "beta");
        assert_eq!(resolve_installed_channel(None, None, "0.5.3-hf1", Some("beta")), "stable");
        assert_eq!(resolve_installed_channel(None, None, "0.4.8-hotfix2", Some("beta")), "stable");
    }

    #[test]
    fn ambiguous_legacy_beta_builds_keep_the_compatibility_fallback() {
        assert_eq!(resolve_installed_channel(None, None, "0.5.0", Some("beta")), "beta");
        assert_eq!(resolve_installed_channel(None, None, "0.5.4", Some("stable")), "stable");
        assert_eq!(resolve_installed_channel(None, None, "0.5.4", None), "stable");
    }
}
