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
and the GTK 3 and Evolution development files. AppIndicator support is
optional; without it, the plugin uses GTK StatusIcon. `libnotify` is optional;
without it, new mail is still indicated by the tray icon.

## Build and install

Run these commands from the repository directory:

```sh
./autogen.sh
./configure --prefix=/usr
make
sudo make install
```

`./configure` prints the Evolution plugin installation directory. To specify a
different directory, pass it explicitly:

```sh
./configure --prefix=/usr \
  --with-plugin-install-dir=/path/to/evolution/plugins
```

To enable AppIndicator support, add `--with-libappindicator=yes` to the
configuration command. If `libnotify` development files are installed,
desktop notifications are built in; the **Properties** menu controls whether
they are shown.

After installation, restart Evolution, open **Edit → Plugins**, and enable
**Evolution On**. The menu name may vary by Evolution version. If the plugin
does not appear, check that the `.eplug` file and shared library were installed
in the directory reported by `./configure`, and that your Evolution version
still supports EPlugin.

## Usage

Click the tray icon to show or hide the Evolution window. With AppIndicator,
select **Show Evolution**. Clicking the icon after a new-mail alert opens the
mail view and selects the folder that received the latest message. Use the
context menu to change the hide settings or choose **Quit**. Hiding or closing
the window does not exit Evolution.
