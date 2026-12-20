// Micorid Horizon 0.1 default desktop layout.
// This script is only run when a user explicitly applies this Global Theme.
// Package installation alone never runs it.
var plasma = getApiVersion(1);

var top = new Panel;
top.location = "top";
top.height = Math.round(gridUnit * 2.5);
top.lengthMode = "fill";
top.hiding = "none";
top.floating = false;

var launcher = top.addWidget("org.kde.plasma.kickoff");
launcher.currentConfigGroup = ["General"];
launcher.writeConfig("icon", "micorid-os");
launcher.currentConfigGroup = ["Shortcuts"];
launcher.writeConfig("global", "Alt+F1");
top.addWidget("org.kde.plasma.appmenu");
top.addWidget("org.kde.plasma.panelspacer");
top.addWidget("org.kde.plasma.systemtray");
var clock = top.addWidget("org.kde.plasma.digitalclock");
clock.currentConfigGroup = ["Appearance"];
clock.writeConfig("showDate", true);
clock.writeConfig("displayEvents", true);

var dock = new Panel;
dock.location = "bottom";
dock.alignment = "center";
dock.height = Math.round(gridUnit * 3.25);
dock.lengthMode = "fit";
dock.floating = true;
dock.hiding = "none";
var tasks = dock.addWidget("org.kde.plasma.icontasks");
tasks.currentConfigGroup = ["General"];
tasks.writeConfig("launchers", "applications:org.kde.dolphin.desktop,applications:firefox-esr.desktop,applications:org.kde.konsole.desktop,applications:org.kde.discover.desktop");
tasks.writeConfig("iconSpacing", 2);
tasks.writeConfig("maxStripes", 1);

// Set the default wallpaper for each screen only when the Global Theme is applied.
desktops().forEach(function (desktop) {
    desktop.wallpaperPlugin = "org.kde.image";
    desktop.currentConfigGroup = ["Wallpaper", "org.kde.image", "General"];
    desktop.writeConfig("Image", "file:///usr/share/wallpapers/MicoridHorizon/contents/images/micorid-horizon-dark.jpg");
});
