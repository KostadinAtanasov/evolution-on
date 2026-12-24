# Evolution On

Evolution On is an Evolution plugin that keeps the application running in the
background and lets you control its window from the system tray.

## What it does

- Hides the Evolution window after it is first shown during startup.
- Hides the window when it is minimized or closed.
- Keeps Evolution running when the window is hidden. Use the tray icon to show
  the window again, or choose **Quit** to exit the application.
- Marks the tray icon when new mail arrives and shows a desktop notification
  when `libnotify` is available and mail popups are enabled.
- Lets you change the three window-hiding options from the icon's
  **Properties** menu.

All three options are enabled by default.

## Requirements

The plugin uses Evolution's legacy EPlugin interface and GTK 3. It must be
built against an Evolution version that still provides that interface.
You also need a C compiler, `pkg-config`, Autotools, `intltool`, `gnome-common`,
the GTK 3 and Evolution development files, and the AppIndicator development
files that provide `appindicator3-0.1`. AppIndicator is required. `libnotify`
is optional; without it, new mail is still indicated by the tray icon.
On Ubuntu, the AppIndicator development package is `libayatana-appindicator3-dev`.

## Build and install

Install the build dependencies for your distribution, then run these commands
from the repository directory:

```sh
./autogen.sh
./configure --prefix=/usr
make
sudo make install
```

The configure step detects Evolution's plugin directory automatically and
prints it at the end. `make install` installs the plugin in that detected
directory; there is no plugin-directory selection option.

If `libnotify` development files are installed, desktop notifications are
built in; the **Properties** menu controls whether they are shown.

After installation, restart Evolution, open **Edit → Plugins**, and enable
**Evolution On**. The menu name may vary by Evolution version. If the plugin
does not appear, check that the `.eplug` file and shared library were installed
in the directory reported by `./configure`, and that your Evolution version
still supports EPlugin.

## Usage

The plugin publishes its tray icon using Ubuntu AppIndicator. The icon can be
shown in GNOME's top bar with an AppIndicator-compatible GNOME Shell extension.
To place tray icons in Quick Settings like Steam, install and enable
[Quick Settings Tray](https://github.com/soltros/quick-settings-tray), then
open the Quick Settings menu and use its **System Tray** section. That
extension currently requires GNOME Shell 50 or 51. Disable other
AppIndicator/StatusNotifier tray extensions first; only one extension can
provide the tray watcher at a time.

To install Quick Settings Tray from its source repository, follow its
installation steps:

```sh
python3 scripts/pack.py
gnome-extensions install --force dist/quick-settings-tray@soltros.zip
```

Log out and back in so GNOME Shell discovers the extension, then enable it:

```sh
gnome-extensions enable quick-settings-tray@soltros
```

Select **Show Evolution** to show or hide the window. After a new-mail alert,
selecting the icon also opens the mail view and selects the folder that
received the latest message. Use **Properties** to change the hide settings or
choose **Quit** to exit. Hiding or closing the window does not exit Evolution.
