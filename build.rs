fn main() {
    println!("cargo:rerun-if-changed=icon.ico");
    #[cfg(target_os = "windows")]
    {
        let mut res = winres::WindowsResource::new();
        res.set_icon("icon.ico");
        res.set("FileDescription", "GTA RichP");
        res.set("ProductName", "GTA RichP");
        let version = std::env::var("CARGO_PKG_VERSION").unwrap_or_else(|_| "0.5.0-rc.1".to_string());
        res.set("ProductVersion", &version);
        res.compile().expect("Failed to embed GTA RichP application icon");
    }
}
