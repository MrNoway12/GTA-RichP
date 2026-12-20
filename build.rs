fn main() {
    #[cfg(target_os = "windows")]
    {
        let mut res = winres::WindowsResource::new();
        res.set_icon("icon.ico");
        res.set("FileDescription", "GTA RP by Sam");
        res.set("ProductName", "GTA RP by Sam");
        res.set("ProductVersion", "0.3.4-hotfix1");
        res.compile().expect("Failed to embed GTA RP by Sam application icon");
    }
}
