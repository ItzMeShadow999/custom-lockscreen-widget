# Custom Lock Screen Widget

A [Windhawk](https://windhawk.net) mod that replaces the Windows 11 lock screen's weather/news widget with your own text, images, looping videos, clocks, music players and custom widgets.

## Install

1. Install [Windhawk](https://windhawk.net).
2. Choose **Create a new mod**, then replace the template with the contents of `custom-lockscreen-widget.wh.cpp`.
3. Compile and enable the mod. x86-64 only.

## Quick start

1. Click the **Lock screen widgets** icon in the taskbar tray (check the ^ arrow if it is hidden).
2. Add widgets, then drag and resize them in the preview. The mouse wheel resizes, Ctrl + wheel rotates.
3. Right-click the tray icon and choose **Lock now** to see the result.

## Features

- Text, image and looping video widgets, one or many, placed anywhere
- Clock styles with custom formats, colors and fonts
- Retro, lyrics and Spotify music players
- Custom `.wid` and `.xaml` widgets with their own settings and visualizers
- Live values such as time, current song, battery, CPU, RAM, disk and network
- Layer ordering, and layout export/import as `.zip`
- Hide or move built-in lock screen parts

## Your files

Content lives in `C:\Windhawk\lockwidget\`. The lock screen cannot read your Downloads, Documents or Desktop folders, so put images and videos there. They are loaded fully into memory, so keep videos short. Your account needs write access to the folder.

The editor saves the layout to `widgets.txt`. Without it, the mod shows `content.txt`.

The full reference (values, widget settings, XAML extras, animations) is in the mod's readme inside Windhawk.

## Widgets

The [`Widgets`](Widgets) folder is for custom widgets. It is empty for now.

## Privacy and security

- Anyone at the lock screen can see your widgets before sign-in. Don't show anything private.
- Lyrics send the song title and artist to lrclib.net.
- Widget scripts stay off until you allow them. Only allow scripts you trust.

## License

[MIT](LICENSE)
