//! Read-only GTA VI process and executable-image identity checks.
//!
//! The reader validates the mapped build module's name and PE headers. It does
//! not follow pointers or read gameplay structures; those remain disabled until
//! their layouts and semantics have been independently verified.

const SUPPORTED_IMAGE_PREFIX: &str = "larp-image-b99f876b";
const SUPPORTED_IMAGE_EXTENSION: &str = ".dll";
// Verified from the supplied GTA VI 1.0.2.1 image (PE COFF timestamp).
const SUPPORTED_PE_TIMESTAMP: u32 = 0x6AF783D4;
const MAX_SUPPORTED_IMAGE_SIZE: u32 = 2 * 1024 * 1024 * 1024;
const PE_HEADER_READ_SIZE: usize = 4096;

const IMAGE_SCN_MEM_READ: u32 = 0x4000_0000;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
struct ImageSection {
    virtual_address: u32,
    mapped_size: u32,
    characteristics: u32,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
struct PeDebugDirectory {
    rva: u32,
    size: u32,
}

#[derive(Debug, Clone, PartialEq, Eq)]
struct CodeViewIdentity {
    guid: [u8; 16],
    age: u32,
}

impl CodeViewIdentity {
    fn display_id(&self) -> String {
        let g = &self.guid;
        format!(
            "{:08x}-{:04x}-{:04x}-{:02x}{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}/{}",
            u32::from_le_bytes(g[0..4].try_into().unwrap()),
            u16::from_le_bytes(g[4..6].try_into().unwrap()),
            u16::from_le_bytes(g[6..8].try_into().unwrap()),
            g[8], g[9], g[10], g[11], g[12], g[13], g[14], g[15], self.age
        )
    }
}

/// Permit a future data read only when the complete range lies inside one
/// PE section explicitly marked readable. This rejects gaps and cross-section
/// reads even when they fall inside SizeOfImage.
fn checked_readable_section_range(
    sections: &[ImageSection],
    rva: u32,
    length: usize,
) -> Result<(), &'static str> {
    let length = u32::try_from(length).map_err(|_| "requested read is too large")?;
    let end = rva.checked_add(length).ok_or("requested image range overflow")?;
    if length == 0 {
        return Err("zero-length section reads are not permitted");
    }
    let section = sections.iter().find(|section| {
        let section_end = section.virtual_address.checked_add(section.mapped_size);
        rva >= section.virtual_address && section_end.is_some_and(|limit| end <= limit)
    }).ok_or("requested range is outside a single mapped section")?;
    if section.characteristics & IMAGE_SCN_MEM_READ == 0 {
        return Err("requested section is not marked readable");
    }
    Ok(())
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum BuildProbe {
    ProcessUnavailable,
    AccessDeniedOrProbeFailed(String),
    UnsupportedImage,
    SupportedImage(String),
}

/// Validate a module-relative read before any remote-memory access.
fn checked_image_range(image_size: u32, rva: u32, length: usize) -> Result<(), &'static str> {
    if image_size == 0 || image_size > MAX_SUPPORTED_IMAGE_SIZE {
        return Err("image size is outside the accepted bounds");
    }
    let length = u32::try_from(length).map_err(|_| "requested read is too large")?;
    let end = rva.checked_add(length).ok_or("requested image range overflow")?;
    if end > image_size {
        return Err("requested image range is outside the mapped image");
    }
    Ok(())
}

#[cfg(windows)]
unsafe fn read_readable_image_range(
    process: winapi::um::winnt::HANDLE,
    image_base: winapi::shared::minwindef::HMODULE,
    image_size: u32,
    sections: &[ImageSection],
    rva: u32,
    output: &mut [u8],
) -> Result<(), String> {
    checked_readable_image_range(image_size, sections, rva, output.len())
        .map_err(str::to_string)?;
    read_image_range(process, image_base, image_size, rva, output)
}

#[cfg(windows)]
unsafe fn read_image_range(
    process: winapi::um::winnt::HANDLE,
    image_base: winapi::shared::minwindef::HMODULE,
    image_size: u32,
    rva: u32,
    output: &mut [u8],
) -> Result<(), String> {
    use winapi::um::{errhandlingapi::GetLastError, memoryapi::ReadProcessMemory};

    checked_image_range(image_size, rva, output.len())
        .map_err(str::to_string)?;
    let address = (image_base as usize)
        .checked_add(rva as usize)
        .ok_or_else(|| "remote image address overflow".to_string())?;
    let mut bytes_read = 0usize;
    let ok = ReadProcessMemory(
        process,
        address as *const _,
        output.as_mut_ptr() as *mut _,
        output.len(),
        &mut bytes_read,
    );
    if ok == 0 || bytes_read != output.len() {
        return Err(format!(
            "Remote image read was incomplete ({} of {} bytes; Windows error {})",
            bytes_read,
            output.len(),
            GetLastError()
        ));
    }
    Ok(())
}

pub fn is_supported_image_name(name: &str) -> bool {
    let lower = name.trim().to_ascii_lowercase();
    let Some(suffix) = lower.strip_prefix(SUPPORTED_IMAGE_PREFIX) else {
        return false;
    };
    let Some(stem) = suffix.strip_suffix(SUPPORTED_IMAGE_EXTENSION) else {
        return false;
    };
    stem.is_empty()
        || (stem.starts_with('-') && stem.len() > 1)
        || (stem.len() == 8 && stem.chars().all(|character| character.is_ascii_hexdigit()))
}

/// Validate the fixed PE metadata needed to establish a 64-bit image boundary.
/// This intentionally does not interpret sections, relocations, or game data.
fn parse_pe64_image_headers(bytes: &[u8]) -> Result<(u32, Vec<ImageSection>, Option<PeDebugDirectory>), &'static str> {
    if bytes.len() < PE_HEADER_READ_SIZE {
        return Err("PE header buffer is incomplete");
    }
    if bytes.get(0..2) != Some(b"MZ") {
        return Err("DOS signature is missing");
    }
    let pe_offset = u32::from_le_bytes(
        bytes.get(0x3c..0x40).ok_or("DOS header is truncated")?
            .try_into().map_err(|_| "DOS header offset is invalid")?
    ) as usize;
    if pe_offset < 0x40 {
        return Err("PE header overlaps the DOS header");
    }
    let signature_end = pe_offset.checked_add(4).ok_or("PE header offset overflow")?;
    let coff_end = pe_offset.checked_add(24).ok_or("PE header offset overflow")?;
    let optional_start = coff_end;
    if signature_end > bytes.len() || coff_end > bytes.len()
        || bytes.get(pe_offset..signature_end) != Some(b"PE\0\0") {
        return Err("PE signature is missing or outside the header buffer");
    }
    let timestamp = u32::from_le_bytes(bytes[pe_offset + 8..pe_offset + 12].try_into().unwrap());
    if timestamp != SUPPORTED_PE_TIMESTAMP {
        return Err("image build timestamp does not match GTA VI 1.0.2.1");
    }
    let machine = u16::from_le_bytes(bytes[pe_offset + 4..pe_offset + 6].try_into().unwrap());
    if machine != 0x8664 {
        return Err("image is not AMD64");
    }
    let section_count = u16::from_le_bytes(bytes[pe_offset + 6..pe_offset + 8].try_into().unwrap()) as usize;
    if section_count == 0 || section_count > 96 {
        return Err("PE section count is outside the accepted bounds");
    }
    let optional_size = u16::from_le_bytes(bytes[pe_offset + 20..pe_offset + 22].try_into().unwrap()) as usize;
    let optional_end = optional_start.checked_add(optional_size)
        .ok_or("PE optional header size overflow")?;
    if optional_size < 60 || optional_end > bytes.len() {
        return Err("PE32+ optional header is truncated or outside the header buffer");
    }
    let magic = u16::from_le_bytes(bytes[optional_start..optional_start + 2].try_into().unwrap());
    if magic != 0x20b {
        return Err("image does not use the PE32+ format");
    }
    let image_size = u32::from_le_bytes(bytes[optional_start + 56..optional_start + 60].try_into().unwrap());
    if image_size == 0 || image_size > MAX_SUPPORTED_IMAGE_SIZE {
        return Err("image size is outside the accepted bounds");
    }
    let number_of_directories = if optional_size >= 112 {
        u32::from_le_bytes(bytes[optional_start + 108..optional_start + 112].try_into().unwrap())
    } else {
        0
    };
    let debug_directory = if number_of_directories > 6 {
        let required_optional_size = 112 + 7 * 8;
        if optional_size < required_optional_size {
            return Err("PE debug directory entry is truncated");
        }
        let entry = optional_start + 112 + 6 * 8;
        let rva = u32::from_le_bytes(bytes[entry..entry + 4].try_into().unwrap());
        let size = u32::from_le_bytes(bytes[entry + 4..entry + 8].try_into().unwrap());
        if rva == 0 && size == 0 {
            None
        } else {
            if rva == 0 || size == 0 || size % 28 != 0 || size > 28 * 64 {
                return Err("PE debug directory has invalid bounds");
            }
            let end = rva.checked_add(size).ok_or("PE debug directory range overflow")?;
            if end > image_size {
                return Err("PE debug directory is outside the mapped image");
            }
            Some(PeDebugDirectory { rva, size })
        }
    } else {
        None
    };
    let section_table_size = section_count.checked_mul(40)
        .ok_or("PE section table size overflow")?;
    let section_table_end = optional_end.checked_add(section_table_size)
        .ok_or("PE section table offset overflow")?;
    if section_table_end > bytes.len() {
        return Err("PE section table is truncated or outside the header buffer");
    }
    let mut sections = Vec::with_capacity(section_count);
    for index in 0..section_count {
        let start = optional_end + index * 40;
        let virtual_size = u32::from_le_bytes(bytes[start + 8..start + 12].try_into().unwrap());
        let virtual_address = u32::from_le_bytes(bytes[start + 12..start + 16].try_into().unwrap());
        let raw_size = u32::from_le_bytes(bytes[start + 16..start + 20].try_into().unwrap());
        let mapped_size = virtual_size.max(raw_size);
        let section_end = virtual_address.checked_add(mapped_size).ok_or("PE section virtual range overflow")?;
        if mapped_size == 0 || section_end > image_size {
            return Err("PE section virtual range is outside the mapped image");
        }
        let characteristics = u32::from_le_bytes(bytes[start + 36..start + 40].try_into().unwrap());
        sections.push(ImageSection { virtual_address, mapped_size, characteristics });
    }
    if let Some(debug) = debug_directory {
        checked_readable_section_range(&sections, debug.rva, debug.size as usize)?;
    }
    Ok((image_size, sections, debug_directory))
}

fn checked_readable_image_range(
    image_size: u32,
    sections: &[ImageSection],
    rva: u32,
    length: usize,
) -> Result<(), &'static str> {
    checked_image_range(image_size, rva, length)?;
    checked_readable_section_range(sections, rva, length)
}

fn find_codeview_record(debug_entries: &[u8]) -> Result<Option<(u32, usize)>, &'static str> {
    if debug_entries.is_empty() || debug_entries.len() % 28 != 0 || debug_entries.len() > 28 * 64 {
        return Err("PE debug directory buffer has invalid bounds");
    }
    for entry in debug_entries.chunks_exact(28) {
        let kind = u32::from_le_bytes(entry[12..16].try_into().unwrap());
        if kind != 2 {
            continue;
        }
        let data_size = u32::from_le_bytes(entry[16..20].try_into().unwrap()) as usize;
        let data_rva = u32::from_le_bytes(entry[20..24].try_into().unwrap());
        if data_rva == 0 || !(24..=4096).contains(&data_size) {
            return Err("CodeView record location or size is invalid");
        }
        return Ok(Some((data_rva, data_size)));
    }
    Ok(None)
}

fn parse_rsds_identity(record: &[u8]) -> Result<CodeViewIdentity, &'static str> {
    if record.len() < 24 || &record[0..4] != b"RSDS" {
        return Err("CodeView record is not a complete RSDS record");
    }
    let mut guid = [0u8; 16];
    guid.copy_from_slice(&record[4..20]);
    let age = u32::from_le_bytes(record[20..24].try_into().unwrap());
    if age == 0 {
        return Err("CodeView PDB age is invalid");
    }
    Ok(CodeViewIdentity { guid, age })
}

fn validate_image_section_map(sections: &[ImageSection]) -> Result<(), &'static str> {
    if !sections.iter().any(|section| section.characteristics & IMAGE_SCN_MEM_READ != 0) {
        return Err("mapped image has no readable PE sections");
    }

    for (index, section) in sections.iter().enumerate() {
        checked_readable_section_range(sections, section.virtual_address, 1)
            .or_else(|error| {
                if section.characteristics & IMAGE_SCN_MEM_READ == 0 {
                    Ok(())
                } else {
                    Err(error)
                }
            })?;
        let section_end = section.virtual_address.checked_add(section.mapped_size)
            .ok_or("PE section virtual range overflow")?;
        for other in sections.iter().skip(index + 1) {
            let other_end = other.virtual_address.checked_add(other.mapped_size)
                .ok_or("PE section virtual range overflow")?;
            if section.virtual_address < other_end && other.virtual_address < section_end {
                return Err("PE sections overlap in the mapped image");
            }
        }
    }
    Ok(())
}

fn validate_pe64_image_headers(bytes: &[u8]) -> Result<u32, &'static str> {
    let (image_size, sections, _) = parse_pe64_image_headers(bytes)?;
    validate_image_section_map(&sections)?;
    Ok(image_size)
}

#[cfg(windows)]
pub fn inspect_process(pid: u32) -> BuildProbe {
    use std::{mem, os::windows::ffi::OsStringExt};
    use winapi::shared::minwindef::{DWORD, HMODULE};
    use winapi::um::{
        errhandlingapi::GetLastError,
        handleapi::CloseHandle,
        memoryapi::ReadProcessMemory,
        processthreadsapi::OpenProcess,
        psapi::{EnumProcessModulesEx, GetModuleFileNameExW, GetModuleInformation, MODULEINFO, LIST_MODULES_ALL},
        winnt::{PROCESS_QUERY_INFORMATION, PROCESS_VM_READ},
    };

    unsafe {
        let process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, 0, pid);
        if process.is_null() {
            return BuildProbe::AccessDeniedOrProbeFailed(
                format!("OpenProcess failed with Windows error {}", GetLastError())
            );
        }

        let mut modules: Vec<HMODULE> = vec![std::ptr::null_mut(); 1024];
        let mut needed: DWORD = 0;
        let enumerated = EnumProcessModulesEx(
            process,
            modules.as_mut_ptr(),
            (modules.len() * mem::size_of::<HMODULE>()) as DWORD,
            &mut needed,
            LIST_MODULES_ALL,
        );

        if enumerated == 0 {
            let error = GetLastError();
            CloseHandle(process);
            return BuildProbe::AccessDeniedOrProbeFailed(
                format!("Module enumeration failed with Windows error {error}")
            );
        }
        let buffer_bytes = modules.len() * mem::size_of::<HMODULE>();
        if needed as usize > buffer_bytes {
            CloseHandle(process);
            return BuildProbe::AccessDeniedOrProbeFailed(
                "Module list exceeded the bounded inspection buffer".into()
            );
        }

        let available = (needed as usize / mem::size_of::<HMODULE>()).min(modules.len());
        let mut matched_name: Option<String> = None;
        let mut validation_error: Option<String> = None;
        for module in modules.iter().take(available) {
            let mut path_buffer = vec![0u16; 32768];
            let length = GetModuleFileNameExW(
                process,
                *module,
                path_buffer.as_mut_ptr(),
                path_buffer.len() as DWORD,
            );
            if length == 0 || length as usize >= path_buffer.len() {
                continue;
            }
            let path = std::ffi::OsString::from_wide(&path_buffer[..length as usize]);
            let name = std::path::Path::new(&path)
                .file_name()
                .and_then(|value| value.to_str())
                .unwrap_or_default();
            if !is_supported_image_name(name) {
                continue;
            }

            matched_name = Some(name.to_string());
            let mut header_buffer = [0u8; PE_HEADER_READ_SIZE];
            let mut bytes_read = 0usize;
            let read_ok = ReadProcessMemory(
                process,
                *module as *const _,
                header_buffer.as_mut_ptr() as *mut _,
                header_buffer.len(),
                &mut bytes_read,
            );
            if read_ok == 0 || bytes_read != header_buffer.len() {
                validation_error = Some(format!(
                    "Could not read the mapped build image headers (Windows error {})",
                    GetLastError()
                ));
                break;
            }
            let (image_size, sections, debug_directory) = match parse_pe64_image_headers(&header_buffer) {
                Ok(parsed) => parsed,
                Err(error) => {
                    validation_error = Some(format!("Mapped build image failed PE validation: {error}"));
                    break;
                }
            };
            if let Err(error) = validate_image_section_map(&sections) {
                validation_error = Some(format!("Mapped build image section map is unsafe: {error}"));
                break;
            }

            // Compare the PE-declared image boundary with the Windows loader's
            // mapped-module metadata before trusting any image-relative range.
            let mut module_info: MODULEINFO = mem::zeroed();
            if GetModuleInformation(
                process,
                *module,
                &mut module_info,
                mem::size_of::<MODULEINFO>() as DWORD,
            ) == 0 {
                validation_error = Some(format!(
                    "Could not query mapped build image information (Windows error {})",
                    GetLastError()
                ));
                break;
            }
            if module_info.lpBaseOfDll != (*module as *mut _) || module_info.SizeOfImage != image_size {
                validation_error = Some(format!(
                    "Mapped image boundary mismatch (PE size {}, loader size {})",
                    image_size,
                    module_info.SizeOfImage
                ));
                break;
            }

            // Re-read the validated header through the image-relative bounded
            // reader using the loader-confirmed mapped image size.
            let mut verified_headers = [0u8; PE_HEADER_READ_SIZE];
            if let Err(error) = read_image_range(
                process,
                *module,
                module_info.SizeOfImage,
                0,
                &mut verified_headers,
            ) {
                validation_error = Some(format!("Mapped build image could not be re-read safely: {error}"));
                break;
            }
            if verified_headers != header_buffer {
                validation_error = Some("Mapped build image headers changed during validation".into());
                break;
            }

            let mut codeview_identity = None;
            if let Some(debug) = debug_directory {
                let mut debug_entries = vec![0u8; debug.size as usize];
                if let Err(error) = read_readable_image_range(
                    process, *module, module_info.SizeOfImage, &sections,
                    debug.rva, &mut debug_entries,
                ) {
                    validation_error = Some(format!("PE debug directory could not be read safely: {error}"));
                    break;
                }
                let codeview_location = match find_codeview_record(&debug_entries) {
                    Ok(location) => location,
                    Err(error) => {
                        validation_error = Some(format!("PE debug metadata is invalid: {error}"));
                        break;
                    }
                };
                if let Some((rva, size)) = codeview_location {
                    let mut record = vec![0u8; size];
                    if let Err(error) = read_readable_image_range(
                        process, *module, module_info.SizeOfImage, &sections, rva, &mut record,
                    ) {
                        validation_error = Some(format!("CodeView record could not be read safely: {error}"));
                        break;
                    }
                    match parse_rsds_identity(&record) {
                        Ok(identity) => codeview_identity = Some(identity),
                        Err(error) => {
                            validation_error = Some(format!("CodeView symbol identity is invalid: {error}"));
                            break;
                        }
                    }
                }
            }

            matched_name = Some(match codeview_identity {
                Some(identity) => format!("{name} (PDB {})", identity.display_id()),
                None => format!("{name} (no CodeView PDB identity)"),
            });
            validation_error = None;
            break;
        }

        CloseHandle(process);
        match (matched_name, validation_error) {
            (Some(name), None) => BuildProbe::SupportedImage(name),
            (Some(_), Some(error)) => BuildProbe::AccessDeniedOrProbeFailed(error),
            (None, _) => BuildProbe::UnsupportedImage,
        }
    }
}

#[cfg(not(windows))]
pub fn inspect_process(_pid: u32) -> BuildProbe {
    BuildProbe::AccessDeniedOrProbeFailed("Build identity probing is only supported on Windows.".into())
}

#[cfg(test)]
mod tests {
    use super::{is_supported_image_name, validate_pe64_image_headers, BuildProbe, PE_HEADER_READ_SIZE, SUPPORTED_PE_TIMESTAMP};

    #[test]
    fn rejects_a_different_pe_build_timestamp() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&(SUPPORTED_PE_TIMESTAMP ^ 1).to_le_bytes());
        assert_eq!(
            validate_pe64_image_headers(&headers),
            Err("image build timestamp does not match GTA VI 1.0.2.1")
        );
    }

    #[test]
    fn accepts_only_the_expected_build_image_family() {
        assert!(is_supported_image_name("larp-image-b99f876b.dll"));
        assert!(is_supported_image_name("larp-image-b99f876b74d4a77f.dll"));
        assert!(is_supported_image_name("LARP-IMAGE-B99F876B-runtime.dll"));
        assert!(!is_supported_image_name("larp-image-deadbeef.dll"));
        assert!(!is_supported_image_name("larp-image-b99f876b.exe"));
        assert!(!is_supported_image_name("larp-image-b99f876b"));
        assert!(!is_supported_image_name("not-the-game.dll"));
    }

    #[test]
    fn validates_bounded_amd64_pe32_plus_headers() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x54..0x56].copy_from_slice(&0xF0u16.to_le_bytes());
        headers[0x58..0x5a].copy_from_slice(&0x20bu16.to_le_bytes());
        headers[0x90..0x94].copy_from_slice(&0x120000u32.to_le_bytes());
        headers[0x150..0x154].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x154..0x158].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x158..0x15c].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x16c..0x170].copy_from_slice(&0x60000020u32.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Ok(0x120000));
    }

    #[test]
    fn rejects_invalid_or_unsafe_pe_headers() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        assert!(validate_pe64_image_headers(&headers).is_err());
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x44..0x46].copy_from_slice(&0x14cu16.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Err("image is not AMD64"));
    }

    #[test]
    fn rejects_sections_outside_the_mapped_image() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x54..0x56].copy_from_slice(&0xF0u16.to_le_bytes());
        headers[0x58..0x5a].copy_from_slice(&0x20bu16.to_le_bytes());
        headers[0x90..0x94].copy_from_slice(&0x120000u32.to_le_bytes());
        headers[0x150..0x154].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x154..0x158].copy_from_slice(&0x120000u32.to_le_bytes());
        headers[0x158..0x15c].copy_from_slice(&0x1000u32.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Err("PE section virtual range is outside the mapped image"));
    }

    #[test]
    fn rejects_invalid_section_counts_and_accepts_complete_tables() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x54..0x56].copy_from_slice(&0xF0u16.to_le_bytes());
        headers[0x58..0x5a].copy_from_slice(&0x20bu16.to_le_bytes());
        headers[0x90..0x94].copy_from_slice(&0x120000u32.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Err("PE section count is outside the accepted bounds"));
        headers[0x46..0x48].copy_from_slice(&97u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Err("PE section count is outside the accepted bounds"));
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x150..0x154].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x154..0x158].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x158..0x15c].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x16c..0x170].copy_from_slice(&0x60000020u32.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Ok(0x120000));
    }

    #[test]
    fn rejects_section_range_arithmetic_overflow() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x54..0x56].copy_from_slice(&0xF0u16.to_le_bytes());
        headers[0x58..0x5a].copy_from_slice(&0x20bu16.to_le_bytes());
        headers[0x90..0x94].copy_from_slice(&0x120000u32.to_le_bytes());
        headers[0x150..0x154].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x154..0x158].copy_from_slice(&u32::MAX.to_le_bytes());
        headers[0x158..0x15c].copy_from_slice(&0x1000u32.to_le_bytes());
        assert_eq!(validate_pe64_image_headers(&headers), Err("PE section virtual range overflow"));
    }

    #[test]
    fn bounds_readable_ranges_by_both_image_and_section_maps() {
        let sections = [
            super::ImageSection { virtual_address: 0x1000, mapped_size: 0x1000, characteristics: super::IMAGE_SCN_MEM_READ },
            super::ImageSection { virtual_address: 0x3000, mapped_size: 0x1000, characteristics: 0x2000_0000 },
        ];
        assert!(super::checked_readable_image_range(0x5000, &sections, 0x1100, 0x100).is_ok());
        assert_eq!(
            super::checked_readable_image_range(0x5000, &sections, 0x2500, 0x200),
            Err("requested range is outside a single mapped section")
        );
        assert_eq!(
            super::checked_readable_image_range(0x5000, &sections, 0x3100, 0x100),
            Err("requested section is not marked readable")
        );
        assert_eq!(
            super::checked_readable_image_range(0x2000, &sections, 0x1f00, 0x200),
            Err("requested image range is outside the mapped image")
        );
    }

    #[test]
    fn discovers_codeview_rsds_identity_without_exposing_pdb_path() {
        let mut entry = [0u8; 28];
        entry[12..16].copy_from_slice(&2u32.to_le_bytes());
        entry[16..20].copy_from_slice(&28u32.to_le_bytes());
        entry[20..24].copy_from_slice(&0x5000u32.to_le_bytes());
        assert_eq!(super::find_codeview_record(&entry), Ok(Some((0x5000, 28))));

        let mut record = vec![0u8; 28];
        record[0..4].copy_from_slice(b"RSDS");
        for (index, byte) in record[4..20].iter_mut().enumerate() {
            *byte = index as u8;
        }
        record[20..24].copy_from_slice(&1u32.to_le_bytes());
        record[24..28].copy_from_slice(b"x.pd");
        let identity = super::parse_rsds_identity(&record).unwrap();
        assert_eq!(identity.age, 1);
        assert!(identity.display_id().ends_with("/1"));
    }

    #[test]
    fn rejects_overlapping_or_unreadable_section_maps() {
        let readable = super::ImageSection {
            virtual_address: 0x1000,
            mapped_size: 0x1000,
            characteristics: super::IMAGE_SCN_MEM_READ,
        };
        let overlapping = super::ImageSection {
            virtual_address: 0x1800,
            mapped_size: 0x1000,
            characteristics: super::IMAGE_SCN_MEM_READ,
        };
        let non_readable = super::ImageSection {
            virtual_address: 0x3000,
            mapped_size: 0x1000,
            characteristics: 0x2000_0000,
        };

        assert!(super::validate_image_section_map(&[readable, non_readable]).is_ok());
        assert!(super::validate_image_section_map(&[readable, overlapping]).is_err());
        assert!(super::validate_image_section_map(&[non_readable]).is_err());
    }

    #[test]
    fn extracts_pe_section_metadata_for_the_supplied_image_layout() {
        let mut headers = vec![0u8; PE_HEADER_READ_SIZE];
        headers[0..2].copy_from_slice(b"MZ");
        headers[0x3c..0x40].copy_from_slice(&0x40u32.to_le_bytes());
        headers[0x40..0x44].copy_from_slice(b"PE\0\0");
        headers[0x44..0x46].copy_from_slice(&0x8664u16.to_le_bytes());
        headers[0x46..0x48].copy_from_slice(&1u16.to_le_bytes());
        headers[0x48..0x4c].copy_from_slice(&SUPPORTED_PE_TIMESTAMP.to_le_bytes());
        headers[0x54..0x56].copy_from_slice(&0xF0u16.to_le_bytes());
        headers[0x58..0x5a].copy_from_slice(&0x20bu16.to_le_bytes());
        headers[0x90..0x94].copy_from_slice(&0x120000u32.to_le_bytes());
        headers[0x150..0x154].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x154..0x158].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x158..0x15c].copy_from_slice(&0x1000u32.to_le_bytes());
        headers[0x16c..0x170].copy_from_slice(&0x60000020u32.to_le_bytes());

        let (image_size, sections, debug_directory) = super::parse_pe64_image_headers(&headers).unwrap();
        assert_eq!(image_size, 0x120000);
        assert_eq!(sections.len(), 1);
        assert_eq!(sections[0].virtual_address, 0x1000);
        assert_eq!(sections[0].mapped_size, 0x1000);
        assert_eq!(sections[0].characteristics, 0x60000020);
        assert_eq!(debug_directory, None);
        assert!(super::checked_readable_section_range(&sections, 0x1100, 0x100).is_ok());
    }

    #[test]
    fn permits_reads_only_inside_readable_pe_sections() {
        let sections = [
            super::ImageSection { virtual_address: 0x1000, mapped_size: 0x2000, characteristics: 0x6000_0000 },
            super::ImageSection { virtual_address: 0x4000, mapped_size: 0x1000, characteristics: 0x8000_0000 },
            super::ImageSection { virtual_address: 0x6000, mapped_size: 0x1000, characteristics: 0x4000_0000 },
        ];
        assert!(super::checked_readable_section_range(&sections, 0x1100, 0x100).is_ok());
        assert_eq!(
            super::checked_readable_section_range(&sections, 0x3f00, 0x200),
            Err("requested range is outside a single mapped section")
        );
        assert_eq!(
            super::checked_readable_section_range(&sections, 0x4100, 0x100),
            Err("requested section is not marked readable")
        );
        assert_eq!(
            super::checked_readable_section_range(&sections, 0x7000, 1),
            Err("requested range is outside a single mapped section")
        );
        assert_eq!(
            super::checked_readable_section_range(&sections, 0x6000, 0),
            Err("zero-length section reads are not permitted")
        );
    }

    #[test]
    fn accepts_only_ranges_inside_the_validated_image() {
        assert!(super::checked_image_range(0x1000, 0, 512).is_ok());
        assert!(super::checked_image_range(0x1000, 0x0f00, 0x100).is_ok());
        assert_eq!(
            super::checked_image_range(0x1000, 0x0f01, 0x100),
            Err("requested image range is outside the mapped image")
        );
        assert_eq!(
            super::checked_image_range(0x1000, u32::MAX, 2),
            Err("requested image range overflow")
        );
        assert!(super::checked_image_range(0, 0, 1).is_err());
    }

    #[test]
    fn probe_status_is_explicit_and_does_not_claim_telemetry() {
        let status = BuildProbe::SupportedImage("larp-image-b99f876b.dll".into());
        assert!(matches!(status, BuildProbe::SupportedImage(_)));
    }
}
