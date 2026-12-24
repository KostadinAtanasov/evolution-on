# Evolution On

Evolution On keeps Evolution running in the background. It hides the window
when Evolution starts, is minimized, or is closed. Use the AppIndicator tray
menu to show the window again or quit Evolution.

The indicator changes to its attention state when new mail arrives. If
`libnotify` is installed, Evolution On can also show a desktop notification.

## Install dependencies

On Debian or Ubuntu, install the build tools, Evolution headers, AppIndicator
library, and Ubuntu's GNOME Shell AppIndicator integration:

```sh
sudo apt update
sudo apt install build-essential autoconf automake libtool intltool \
  gnome-common pkg-config libgtk-3-dev evolution-dev \
  libayatana-appindicator3-dev libnotify-dev \
  gnome-shell-extension-appindicator
```

The GNOME extension is named **AppIndicator and KStatusNotifierItem Support**
and displays indicators; it is not the library used to compile this plugin.
The development package above provides that library. `configure` also accepts
the classic `appindicator3-0.1` development package if it is installed instead.

Ubuntu normally enables its AppIndicator GNOME Shell extension by default. If
the tray icon does not appear, enable **AppIndicator and KStatusNotifierItem
Support** in the **Extensions** application and log out and back in. No
additional tray or Quick Settings extension is required.

## Build and install

From the repository directory, run:

```sh
./autogen.sh
./configure --prefix=/usr
make
sudo make install
```

The installer automatically detects Evolution's plugin directory. The
`configure` output prints the directory used; no plugin path needs to be
selected.

Restart Evolution and enable **Evolution On** in **Edit → Plugins**.

## Use

The tray menu lets you show or hide Evolution, open **Properties**, or choose
**Quit**. All three hide options are enabled by default and can be changed in
**Properties**. Hiding or closing the window leaves Evolution running.

When new mail arrives, the AppIndicator icon switches to its attention state.
Selecting the indicator opens Evolution and selects the folder that received
the latest message. Desktop notifications are also available when supported
and enabled in **Properties**.

This plugin requires an Evolution version that still supports the legacy
EPlugin interface.
