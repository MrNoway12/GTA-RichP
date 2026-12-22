fn main() {
    #[cfg(target_os = "windows")]
    {
        let mut res = winres::WindowsResource::new();
        res.set_icon("icon.ico");
        res.set("FileDescription", "GTA RichP");
        res.set("ProductName", "GTA RichP");
        res.set("ProductVersion", env!("CARGO_PKG_VERSION"));
        res.compile().expect("Failed to embed GTA RichP application icon");
    }
}
