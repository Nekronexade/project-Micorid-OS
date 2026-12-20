# Plymouth theme prototype

The script uses a static logo and a short progress line; it adds no daemon. It is **not ready to activate**: password and question callbacks for encrypted disks, keyboard input, shutdown/resume modes, and framebuffer fallback have not been implemented or tested. Do not set it as the system theme until those flows pass in a disposable encrypted VM. Package installation does not select a Plymouth theme or rebuild an initramfs.
