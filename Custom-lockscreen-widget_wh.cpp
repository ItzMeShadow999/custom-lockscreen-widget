// ==WindhawkMod==
// @id              custom-lockscreen-widget
// @name            Custom Lock Screen Widget
// @description     Replace the lock screen's widget area with your own text, images and looping videos (one or many), placed wherever you like.
// @version         1.4.0
// @author          ItzMeShadow999
// @license         GPL-3.0-only
// @github          https://github.com/ItzMeShadow999
// @include         LockApp.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lshlwapi -lgdiplus -lgdi32 -lcomctl32 -lcomdlg32 -lshell32 -ldwrite -ld2d1 -lpowrprof -ldwmapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Custom Lock Screen Widget

Replaces the Windows 11 lock screen's weather/news widget with your own text,
images, looping videos, clocks, music players and custom widgets.

## Quick start
1. Turn the mod on.
2. Click the **Lock screen widgets** icon in the taskbar tray (check the ^ arrow
   if it is hidden). Drag it next to the arrow to keep it visible.
3. Add widgets, then drag and resize them in the preview.
4. Press **Lock now** (right-click the tray icon) to see the result.

Right-click the tray icon to also open the content folder.

## Your files
Everything lives in `C:\Windhawk\lockwidget\`. The lock screen cannot read your
Downloads, Documents or Desktop folders, so put images and videos here.
Videos and images are loaded fully into memory, so keep videos short.

The editor saves your layout to `widgets.txt` in that folder. Without that file,
the mod shows the single file `content.txt`. **Back to single widget** removes
the layout. Your user account needs write access to the folder.

## Windhawk settings
The settings page only has **Hide or move lock screen parts**. Everything else
is set in the editor.

| Field | Meaning |
|---|---|
| Part | `@clock`, `@date`, `@media`, `@network`, `@battery`, `@status` (Wi-Fi and battery), `@pin`, `Add widgets`, an element name, or text on screen |
| Hide | hides the part |
| X, Y | new center, from 0 to 1; empty keeps its place |
| Opacity | 0 to 100 |

The Windhawk log lists the names you can use a few seconds after the lock screen
appears. Parts drawn by the sign-in process, such as the PIN box on some PCs,
cannot be changed.

## In the editor
- The preview shows Windows' own parts where your last lock screen had them. Lock
  once after installing and wait a few seconds, so the mod can measure them.
- **Clock settings:** clock style, time format, colors and fonts.
- **Text color, Opacity, This widget:** options for the selected widget.
- **Send backward / Bring forward:** layer order.
- **Behind the clock:** draws the selected widget under the clock.
- Mouse wheel resizes a widget; Ctrl + wheel rotates it.
- **Widget tags:** add `// @tag Viz` to a `.wid` (or `<!-- @tag Viz -->` to a
  `.xaml`) to set the tag shown in the editor's layer list. Default: `Widget`.
- **Export / Import widget layout:** save or load a layout as a `.zip`.

## Players
The retro, lyrics and Spotify players hide while nothing is playing. Right-click
a player for its colors, corners and **Animation**.

## Built-in values
Type these in a text widget or a custom widget's XAML. `{title|Nothing playing}`
shows the text after `|` when the value is empty.

| Value | Shows |
|---|---|
| `{HH}` `{H}` `{hh}` `{h}` `{mm}` `{ss}` `{tt}` | time |
| `{dddd}` `{ddd}` `{d}` `{MMMM}` `{MMM}` `{yyyy}` | date |
| `{title}` `{artist}` `{album}` `{status}` | current song |
| `{position}` `{duration}` `{remaining}` | song times |
| `{progress}` `{progressfraction}` | 0-100 or 0-1 |
| `{playicon}` `{musicvisibility}` | play/pause symbol (Segoe MDL2 Assets), `Visible` or `Collapsed` |
| `{lyric}` `{nextlyric}` | current and next synced line |
| `{battery}` `{batterytime}` `{charging}` `{power}` | battery and power |
| `{cpu}` `{ram}` | percent in use |
| `{ramused}` `{ramfree}` `{ramtotal}` | GB |
| `{disk}` `{diskused}` `{diskfree}` `{disktotal}` | percent, then GB |
| `{network}` `{signal}` | Wi-Fi name, bars 0-5 |
| `{volume}` `{muted}` | sound |
| `{uptime}` `{user}` `{computer}` `{greeting}` | PC and user |

## Separate lyrics and player
Right-click the lyrics player and choose **Separate lyrics from player** to get
two widgets, **Lyrics** and **Player**. Forking either one copies only that half.

## Split any widget
Right-click your own custom widget (`.wid` or `.xaml`) and choose **Split into
widgets**. Each line is one piece: type a name on each. Pieces with the same name
stay together. The widget needs at least two pieces. Built-in widgets are not
taken apart this way.

## Custom widgets
Add a `.wid` with **Add widgets > Custom widget**, or right-click a clock, text,
player or custom widget and choose **Fork as custom widget** to get an editable
copy (not the visualizer). **Edit code** opens it in Notepad; the widget updates
when you save. Scripts stay off until you choose **Apply script changes** and
allow them. Only allow scripts you trust.

### Widget settings
A `.wid` can add its own options, shown under **This widget**. Use `{set:key}`
in the XAML. Changes are saved to `Name.settings.txt`, which a script can read
through `$settings`.

```
// ==Settings==
color|accent|Accent color|#FF1ED760
toggle|art|Show album art|on
choice|corner|Corners|12|Square=0,Rounded=12,Pill=40
number|size|Title size|20|10-60
text|greet|Greeting|Hello
// ==/Settings==
```

A `toggle` gives `Visible` or `Collapsed`.

### XAML extras
- `x:Name="media_art"` on an `Image`, `Border`, `Ellipse` or `Rectangle` shows the cover.
- `Tag="file:cat.png"` on the same elements shows a picture from the widget's own
  folder. Keep it next to the `.wid`; adding, forking and exporting copy it.
- `media_playpause`, `media_prev`, `media_next` on a `Border` with a background
  control the music.
- `{data:key|fallback}` inserts a data file value as text.
- `{raw:key|fallback}` inserts it as XAML. Never pass web content through it.

### Visualizers
Name elements `viz_0`, `viz_1`, ... (no gaps, up to 128), bass first. `viz_level`
follows overall loudness. `Tag` picks the motion:

| Tag | Motion |
|---|---|
| `y` (default) | grows in height; `RenderTransformOrigin="0.5,1"` grows upward |
| `x` | grows in width |
| `xy:0.5` | pulses up to 1.5 times |
| `rotate:360` | turns up to that many degrees |
| `lift:20` | jumps up that many units |
| `opacity` | fades in |
| `grow:0.2` | reveals from the bottom (needs `Width` and `Height`) |

For album colors, add `SolidColorBrush x:Key="album_a"` or
`LinearGradientBrush x:Key="album_bars"` to the top element's resources. The mod
replaces `RenderTransform`, so wrap the element if you need your own.

### Animations
Put a storyboard with `x:Key="animation"` in the top element's resources.
Animating `Width` or `Height` needs `EnableDependentAnimation="True"`.

## Privacy and security
- Anyone at the lock screen can see your widgets **before sign-in**. Don't show
  anything private.
- Lyrics send the song title and artist to lrclib.net.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- elements:
  - - match: ""
      $name: Part
      $description: '@clock, @date, @media, @network, @battery, @status, @pin, Add widgets, or text on screen'
    - hide: false
      $name: Hide
    - x: ""
      $name: X
      $description: '0 to 1; empty keeps its place'
    - y: ""
      $name: Y
      $description: '0 to 1; empty keeps its place'
    - opacity: 100
      $name: Opacity
      $description: '0 to 100'
  $name: Hide or move lock screen parts
  $description: 'To open the editor, click the "Lock screen widgets" icon in the taskbar tray (check the ^ arrow if it is hidden). Everything else is set up there.'
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audioclient.h>
#include <complex>
#undef GetCurrentTime
#include <shcore.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <winrt/Windows.Foundation.h>
#include <powrprof.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <array>
#include <initializer_list>
#include <optional>
#include <mutex>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.UserProfile.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Web.Http.h>
#include <winrt/Windows.Web.Http.Headers.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <array>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>

#include <commctrl.h>
#include <commdlg.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objidl.h>
#include <array>
#include <algorithm>
#include <map>
#include <functional>
using std::max;
using std::min;
#include <gdiplus.h>
#include <memory>
#include <cmath>
#include <cstdarg>

void DiagLog(PCWSTR fmt, ...);
#include <atomic>
#include <cwctype>
#include <string>
#include <vector>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxi = winrt::Windows::UI::Xaml::Media::Imaging;
namespace wuxsh = winrt::Windows::UI::Xaml::Shapes;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wmc = winrt::Windows::Media::Core;
namespace wmp = winrt::Windows::Media::Playback;
namespace wss = winrt::Windows::Storage::Streams;
namespace wf = winrt::Windows::Foundation;


enum class ContentType { Text, Image, Video };
enum class HAlign { Left, Center, Right };
enum class VAlign { Top, Center, Bottom };

enum LookPart {
    kTint, kBorder, kEdge, kFrost, kShadow, kThickness, kDigits, kCard, kGlow, kDate, kOther, kLookCount
};
using LookValues = std::array<int, kLookCount>;
struct LookField { PCWSTR key, label; };
constexpr LookField kLookFields[kLookCount] = {
    {L"tint", L"Glass: body tint"}, {L"border", L"Glass: border"}, {L"edge", L"Glass: edge refraction"},
    {L"frost", L"Glass: frosted backdrop"}, {L"shadow", L"Glass: shadow"},
    {L"thickness", L"Glass: border thickness"}, {L"digits", L"Digits"}, {L"card", L"Card or frame"},
    {L"glow", L"Glow"}, {L"date", L"Date and AM/PM"}, {L"other", L"Other parts"},
};
constexpr int LookMax(int part) { return part == kThickness ? 60 : 100; }
constexpr LookValues kNoOwnLook = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

struct Look {
    LookValues v = {100, 100, 100, 100, 100, 0, 100, 100, 100, 100, 100};
    bool clear = false;
    double Of(LookPart part) const { return v[part] / 100.0; }
};

struct Settings {
    ContentType contentType = ContentType::Text;
    std::wstring contentPath;
    std::wstring extension;
    int refreshSeconds = 30;
    bool hideDefaultWidgets = true;
    HAlign hAlign = HAlign::Center;
    VAlign vAlign = VAlign::Bottom;
    int marginX = 48;
    int marginY = 64;
    int offsetX = 0;
    int offsetY = 0;
    int boxWidth = 420;
    int boxHeight = 260;
    int fontSize = 22;
    std::wstring fontColorHex = L"#FFFFFFFF";
    bool muteVideo = true;
    std::wstring playerAnimation = L"fade";
};

Settings g_settings;

std::wstring DefaultSetting(PCWSTR name, PCWSTR fallback = L"") {
    static const std::pair<PCWSTR, PCWSTR> kDefaults[] = {
        {L"contentType", L"auto"},
        {L"contentPath", L"C:\\Windhawk\\lockwidget\\content.txt"},
        {L"refreshSeconds", L"30"},
        {L"playerAnimation", L"fade"},
        {L"hideDefaultWidgets", L"1"},
        {L"horizontalAlignment", L"center"},
        {L"verticalAlignment", L"bottom"},
        {L"marginX", L"48"},
        {L"marginY", L"64"},
        {L"offsetX", L"0"},
        {L"offsetY", L"0"},
        {L"boxWidth", L"420"},
        {L"boxHeight", L"260"},
        {L"fontSize", L"22"},
        {L"fontColorHex", L"#FFFFFFFF"},
        {L"muteVideo", L"1"},
        {L"clockStyle", L"defaultOnly"},
        {L"timeFormat", L"auto"},
        {L"showSeconds", L"auto"},
        {L"clockFontSize", L"0"},
        {L"clockAlignment", L"auto"},
        {L"verticalOffset", L"0"},
        {L"showDateCapsule", L"1"},
        {L"showBatteryStatus", L"0"},
        {L"clearlineSettings.fontWeight", L"default"},
        {L"clearlineSettings.textColor", L"default"},
        {L"clearlineSettings.fontFamily", L"default"},
        {L"clearlineSettings.showShadow", L"1"},
        {L"clearlineSettings.liquidGlass", L"-1"},
        {L"clearlineSettings.verticalStretch", L"175"},
        {L"stackedSettings.variant", L"bahnschrift"},
        {L"stackedSettings.rowSpacing", L"0"},
        {L"stackedSettings.minuteOpacity", L"0"},
        {L"stackedSettings.textColor", L"default"},
        {L"stackedSettings.fontFamily", L"default"},
        {L"stackedSettings.showShadow", L"1"},
        {L"stackedSettings.liquidGlass", L"0"},
        {L"terminalSettings.colorPreset", L"amber"},
        {L"terminalSettings.showPromptBar", L"1"},
        {L"terminalSettings.showGlow", L"1"},
        {L"terminalSettings.cardOpacity", L"165"},
        {L"flapSettings.glassOpacity", L"45"},
        {L"flapSettings.cornerRadius", L"-1"},
        {L"flapSettings.showSplitSeam", L"1"},
        {L"flapSettings.digitColor", L"default"},
        {L"hudSettings.colorPreset", L"default"},
        {L"hudSettings.frameColor", L"default"},
        {L"hudSettings.digitColor", L"default"},
        {L"hudSettings.accentColor", L"default"},
        {L"hudSettings.secondsColor", L"default"},
        {L"hudSettings.glowColor", L"default"},
        {L"hudSettings.showHeaderBar", L"1"},
        {L"hudSettings.chassisOpacity", L"170"},
    };
    for (auto& [key, value] : kDefaults) {
        if (!wcscmp(key, name)) return value;
    }
    return fallback;
}


std::wstring LowerExtension(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    size_t slash = path.find_last_of(L"\\/");
    if (dot == std::wstring::npos || (slash != std::wstring::npos && dot < slash)) {
        return L"";
    }
    std::wstring ext = path.substr(dot + 1);
    for (auto& c : ext) c = (wchar_t)towlower(c);
    return ext;
}

ContentType DetectContentType(const std::wstring& setting, const std::wstring& ext) {
    if (setting == L"image") return ContentType::Image;
    if (setting == L"video") return ContentType::Video;
    if (setting == L"text") return ContentType::Text;

    if (ext == L"png" || ext == L"jpg" || ext == L"jpeg" || ext == L"gif" ||
        ext == L"bmp" || ext == L"webp") {
        return ContentType::Image;
    }
    if (ext == L"mp4" || ext == L"m4v" || ext == L"mov" || ext == L"wmv" ||
        ext == L"avi" || ext == L"webm") {
        return ContentType::Video;
    }
    return ContentType::Text;
}

HAlign ParseHAlign(const std::wstring& s) {
    if (s == L"left") return HAlign::Left;
    if (s == L"right") return HAlign::Right;
    return HAlign::Center;
}

VAlign ParseVAlign(const std::wstring& s) {
    if (s == L"top") return VAlign::Top;
    if (s == L"center") return VAlign::Center;
    return VAlign::Bottom;
}

namespace clockkit { void LoadSettings(); }
bool ClockKitActive();

void LoadSettings() {
    g_settings.contentPath = DefaultSetting(L"contentPath", L"C:\\Windhawk\\lockwidget\\content.txt");
    g_settings.extension = LowerExtension(g_settings.contentPath);
    g_settings.contentType = DetectContentType(DefaultSetting(L"contentType", L"auto"), g_settings.extension);
    g_settings.refreshSeconds = _wtoi(DefaultSetting(L"refreshSeconds").c_str());
    if (g_settings.refreshSeconds < 1) g_settings.refreshSeconds = 30;
    g_settings.hideDefaultWidgets = _wtoi(DefaultSetting(L"hideDefaultWidgets").c_str()) != 0;
    g_settings.hAlign = ParseHAlign(DefaultSetting(L"horizontalAlignment", L"center"));
    g_settings.vAlign = ParseVAlign(DefaultSetting(L"verticalAlignment", L"bottom"));
    g_settings.marginX = _wtoi(DefaultSetting(L"marginX").c_str());
    g_settings.marginY = _wtoi(DefaultSetting(L"marginY").c_str());
    g_settings.offsetX = _wtoi(DefaultSetting(L"offsetX").c_str());
    g_settings.offsetY = _wtoi(DefaultSetting(L"offsetY").c_str());
    g_settings.boxWidth = _wtoi(DefaultSetting(L"boxWidth").c_str());
    g_settings.boxHeight = _wtoi(DefaultSetting(L"boxHeight").c_str());
    g_settings.fontSize = _wtoi(DefaultSetting(L"fontSize").c_str());
    if (g_settings.fontSize < 4) g_settings.fontSize = 22;
    g_settings.fontColorHex = DefaultSetting(L"fontColorHex", L"#FFFFFFFF");
    g_settings.muteVideo = _wtoi(DefaultSetting(L"muteVideo").c_str()) != 0;
    g_settings.playerAnimation = DefaultSetting(L"playerAnimation", L"fade");
    clockkit::LoadSettings();
}


struct PlayerTune {
    static constexpr int kCount = 5;
    int v[kCount] = {100, 100, 100, 100, 100};
    int style = 1;
    double Album() const { return v[0] / 100.0; }
    double Length() const { return v[1] / 100.0; }
    double Thick() const { return v[2] / 100.0; }
    double Numbers() const { return v[3] / 100.0; }
    double Buttons() const { return v[4] / 100.0; }
};
const wchar_t* const kTuneNames[PlayerTune::kCount] = {L"Album size", L"Line length", L"Line thickness",
                                                      L"Numbers size", L"Controls size"};
const int kTuneMin[PlayerTune::kCount] = {50, 40, 50, 70, 60};
const int kTuneMax[PlayerTune::kCount] = {180, 125, 300, 250, 180};

PlayerTune ParseTune(const std::wstring& s) {
    PlayerTune t;
    int v[6] = {100, 100, 100, 100, 100, 1};
    swscanf(s.c_str(), L"%d,%d,%d,%d,%d,%d", v, v + 1, v + 2, v + 3, v + 4, v + 5);
    for (int i = 0; i < PlayerTune::kCount; i++) t.v[i] = std::clamp(v[i], kTuneMin[i], kTuneMax[i]);
    t.style = v[5] ? 1 : 0;
    return t;
}

std::wstring TuneText(const PlayerTune& t) {
    std::wstring s;
    for (int i = 0; i < PlayerTune::kCount; i++) s += std::to_wstring(t.v[i]) + L",";
    s += std::to_wstring(t.style);
    return s == L"100,100,100,100,100,1" ? L"" : s;
}

struct PlayerLayout {
    double art, artY, textX, artistY, titleY, barX, barY, barW, barH, numW, numSize, atX, lenX, numY,
        btnY, btnW, btnH, pitch, height;
};

PlayerLayout LayoutPlayer(double top, const PlayerTune& t) {
    PlayerLayout l;
    l.art = 90 * t.Album();
    l.artY = top + 12;
    l.textX = 60 + l.art + 16;
    l.artistY = top + 22 + (l.art - 90) / 2;
    l.titleY = l.artistY + 28;
    l.barW = 460 * t.Length();
    l.barH = 6 * t.Thick();
    l.barX = 300 - l.barW / 2;
    l.numSize = 12 * t.Numbers();
    l.numW = 44 * t.Numbers();
    const double line = l.numSize * 1.4, tall = std::max(l.barH, line);
    const double mid = top + 12 + std::max(l.art, 90.0) + 32 + (tall - 16.8) / 2;
    l.barY = mid - l.barH / 2;
    const bool beside = l.barX >= 54 * t.Numbers();
    l.atX = beside ? l.barX - 50 * t.Numbers() : l.barX;
    l.lenX = beside ? l.barX + l.barW + 10 * t.Numbers() : l.barX + l.barW - l.numW;
    l.numY = beside ? mid - l.numSize * 0.7 : mid + l.barH / 2 + 4;
    const double bottom = beside ? mid + tall / 2 : l.numY + line;
    l.btnW = 40 * t.Buttons();
    l.btnH = (t.style ? 40 : 34) * t.Buttons();
    l.pitch = (t.style ? 56 : 50) * t.Buttons();
    l.btnY = bottom + (t.style ? 12 : 15.6);
    l.height = l.btnY + l.btnH + 8 - top;
    return l;
}

std::vector<std::vector<std::pair<double, double>>> ControlIcon(int kind) {
    if (kind == 1) return {{{-5, -8}, {8, 0}, {-5, 8}}};
    if (kind == 3) return {{{-6, -8}, {-2, -8}, {-2, 8}, {-6, 8}}, {{2, -8}, {6, -8}, {6, 8}, {2, 8}}};
    const double d = kind == 2 ? 1 : -1;
    return {{{-9 * d, -7}, {2 * d, 0}, {-9 * d, 7}}, {{3 * d, -7}, {7 * d, -7}, {7 * d, 7}, {3 * d, 7}}};
}

enum SpotAction { kSpotNone, kSpotShuffle, kSpotPrev, kSpotPlay, kSpotNext, kSpotRepeat, kSpotSeek, kSpotMute, kSpotVolume, kSpotExpand };
struct SpotState {
    std::wstring title, artist, at = L"0:00", end = L"0:00";
    double done = 0;
    bool playing = false, shuffle = false;
    int repeat = 0;
    double volume = 1;
    bool muted = false;
    std::wstring colors;
    bool sharp = false;
    std::wstring bg;
};
struct SpotShape {
    enum Kind { Box, Fill, Line, Text, Art } kind;
    double x = 0, y = 0, w = 0, h = 0, r = 0;
    uint32_t color = 0xFFFFFF, color2 = 0;
    std::vector<std::pair<double, double>> points;
    std::wstring text;
    bool bold = false;
};
struct SpotHit { SpotAction action; double x, y, w, h; };
struct SpotScene {
    double height = 0;
    std::vector<SpotShape> shapes;
    std::vector<SpotHit> hits;
};

constexpr int kSpotParts = 11;
const PCWSTR kSpotPartNames[kSpotParts] = {L"Card background", L"Song title", L"Artist", L"Time", L"Buttons",
    L"Play button", L"Play icon", L"Shuffle/repeat on", L"Progress bar", L"Progress track", L"Bottom icons"};

uint32_t SpotColor(const std::wstring& list, int part, uint32_t fallback) {
    size_t start = 0;
    for (int i = 0; i < part; i++) {
        start = list.find(L',', start);
        if (start == std::wstring::npos) return fallback;
        start++;
    }
    size_t end = list.find(L',', start);
    if (end == std::wstring::npos) end = list.size();
    return end - start == 6 ? (uint32_t)wcstoul(list.substr(start, 6).c_str(), nullptr, 16) : fallback;
}

std::wstring SpotBackground(const std::wstring& mode) {
    if (mode.rfind(L"album", 0) != 0) return mode;
    return mode.size() > 6 ? mode.substr(6) : L"";
}

std::wstring SpotMode(bool album, const std::wstring& bg) {
    if (!album) return bg;
    return bg.empty() ? L"album" : L"album," + bg;
}

bool SpotLayered(const std::wstring& bg) {
    return bg == L"glass" || bg == L"liquid" || bg == L"clear" || bg.rfind(L"blur", 0) == 0;
}

SpotScene MakeSpotify(const SpotState& s, const PlayerTune& t) {
    auto own = [&](int part, uint32_t fallback) { return SpotColor(s.colors, part, fallback); };
    const uint32_t kGreen = own(7, 0x1ED760), kDim = own(10, 0xB3B3B3);
    const uint32_t kOff = own(4, 0xB3B3B3), kSkip = own(4, 0xD0D0D0), kTime = own(3, 0xB3B3B3);
    const uint32_t kTrack = own(9, 0x5E5E5E);
    SpotScene out;
    const double art = 48 * t.Album(), grow = std::max(0.0, art - 48), b = t.Buttons();
    const double big = std::max(0.0, 13 * b - 13);
    const double row = 81 + grow + big, num = 9 * t.Numbers(), numW = num * 3.4;
    const double barH = 3 * t.Thick(), barW = std::min(180 * t.Length(), 320 - 2 * (numW + 14));
    const double barX = 160 - barW / 2, barY = 107 + grow + 2 * big + std::max(0.0, std::max(barH, num) - 9) / 2;
    const double foot = barY + std::max(barH, num) / 2 + 17;
    out.height = foot + 20;

    auto box = [&](double x, double y, double w, double h, double r, uint32_t color, uint32_t color2 = 0) {
        out.shapes.push_back({SpotShape::Box, x, y, w, h, r, color, color2});
    };
    auto words = [&](const std::wstring& text, double x, double y, double w, double size, uint32_t color, bool bold) {
        out.shapes.push_back({SpotShape::Text, x, y, w, size * 1.4, size, color, 0, {}, text, bold});
    };
    auto shape = [&](SpotShape::Kind kind, double cx, double cy, double k, uint32_t color,
                     std::vector<std::pair<double, double>> points, double stroke = 1.3) {
        for (auto& pt : points) pt = {cx + pt.first * k, cy + pt.second * k};
        SpotShape one{kind};
        one.r = stroke * k;
        one.color = color;
        one.points = std::move(points);
        out.shapes.push_back(std::move(one));
    };
    auto line = [&](double cx, double cy, double k, uint32_t color, std::vector<std::pair<double, double>> pts) {
        shape(SpotShape::Line, cx, cy, k, color, std::move(pts));
    };
    auto ring = [](double radius, double from, double to) {
        std::vector<std::pair<double, double>> pts;
        for (int i = 0; i <= 24; i++) {
            const double a = (from + (to - from) * i / 24) * 3.14159265358979 / 180;
            pts.push_back({radius * cos(a), radius * sin(a)});
        }
        return pts;
    };

    if (!SpotLayered(s.bg)) box(0, 0, 320, out.height, 12, own(0, 0x1F1F1F));
    out.shapes.push_back({SpotShape::Art, 19, 19, art, art, 6});
    const double textX = 19 + art + 9;
    words(s.title, textX, 27, 282 - textX, 11.5, own(1, 0xFFFFFF), true);
    words(s.artist, textX, 45, 282 - textX, 9.5, own(2, 0xB3B3B3), false);

    line(296, 43, 1, kDim, {{-6, -4}, {6, -4}});
    line(296, 43, 1, kDim, {{-6, 0}, {6, 0}});
    line(296, 43, 1, kDim, {{-6, 4}, {2, 4}});

    const double spread = std::min(b, 1.4);
    const double sx = 160 - 61 * spread, px = 160 - 32 * spread, nx = 160 + 32 * spread, rx = 160 + 61 * spread;
    const uint32_t mix = s.shuffle ? kGreen : kOff, rep = s.repeat ? kGreen : kOff;
    line(sx, row, b, mix, {{-7, 4}, {-3, 4}, {3, -4}, {7, -4}});
    line(sx, row, b, mix, {{-7, -4}, {-3, -4}, {3, 4}, {7, 4}});
    line(sx, row, b, mix, {{4, -7}, {7, -4}, {4, -1}});
    line(sx, row, b, mix, {{4, 1}, {7, 4}, {4, 7}});
    for (const auto& part : ControlIcon(0)) shape(SpotShape::Fill, px, row, 0.7 * b, kSkip, part);
    for (const auto& part : ControlIcon(2)) shape(SpotShape::Fill, nx, row, 0.7 * b, kSkip, part);
    box(160 - 13 * b, row - 13 * b, 26 * b, 26 * b, 13 * b, own(5, 0xFFFFFF));
    for (const auto& part : ControlIcon(s.playing ? 3 : 1)) shape(SpotShape::Fill, 160, row, 0.75 * b, own(6, 0x121212), part);
    line(rx, row, b, rep, {{-2, 5}, {-4, 5}, {-7, 2}, {-7, -2}, {-4, -5}, {4, -5}, {7, -2}, {7, 2}, {4, 5}, {1, 5}});
    line(rx, row, b, rep, {{4, 2}, {1, 5}, {4, 8}});
    if (s.repeat == 1) words(L"1", rx - 3 * b, row - 5 * b, 10 * b, 7 * b, rep, true);

    words(s.at, barX - numW - 8, barY + barH / 2 - num * 0.7, numW, num, kTime, false);
    words(s.end, barX + barW + 8, barY + barH / 2 - num * 0.7, numW, num, kTime, false);
    box(barX, barY, barW, barH, barH / 2, kTrack);
    if (s.done > 0) box(barX, barY, std::max(barH, barW * s.done), barH, barH / 2, own(8, 0xFF8A00), std::max(own(8, 0xE8372C), 1u));

    line(176, foot, 1, kDim, {{-5, -5}, {5, -5}, {5, 2}, {-5, 2}, {-5, -5}});
    line(176, foot, 1, kDim, {{-7, 5}, {7, 5}});
    line(196, foot, 1, kDim, {{-6, -2}, {-3, -2}, {1, -5}, {1, 5}, {-3, 2}, {-6, 2}, {-6, -2}});
    if (s.muted) {
        line(196, foot, 1, kDim, {{4, -3}, {9, 3}});
        line(196, foot, 1, kDim, {{9, -3}, {4, 3}});
    } else {
        const int waves = s.volume <= 0 ? 0 : s.volume < 0.34 ? 1 : s.volume < 0.67 ? 2 : 3;
        for (int i = 0; i < waves; i++) line(196, foot, 1, kDim, ring(3.5 + i * 2.5, -45, 45));
    }
    box(213, foot - 1.5, 68, 3, 1.5, kTrack);
    if (!s.muted && s.volume > 0) box(213, foot - 1.5, 68 * s.volume, 3, 1.5, kDim);
    line(297, foot, 1, kDim, {{1, -5}, {5, -5}, {5, -1}});
    line(297, foot, 1, kDim, {{-1, 5}, {-5, 5}, {-5, 1}});

    const double tall = 26 * b;
    out.hits = {{kSpotShuffle, sx - 11 * b, row - tall / 2, 22 * b, tall},
                {kSpotPrev, px - 10 * b, row - tall / 2, 20 * b, tall},
                {kSpotPlay, 160 - 13 * b, row - tall / 2, 26 * b, tall},
                {kSpotNext, nx - 10 * b, row - tall / 2, 20 * b, tall},
                {kSpotRepeat, rx - 11 * b, row - tall / 2, 22 * b, tall},
                {kSpotSeek, barX, barY - 6, barW, barH + 12},
                {kSpotMute, 188, foot - 9, 20, 18},
                {kSpotVolume, 213, foot - 9, 68, 18},
                {kSpotExpand, 287, foot - 9, 20, 18}};
    if (s.sharp) {
        for (auto& one : out.shapes) {
            if ((one.kind == SpotShape::Box || one.kind == SpotShape::Art) && !(one.w == 26 * b && one.h == 26 * b)) one.r = 0;
        }
    }
    return out;
}

struct WidgetSpec {
    bool legacy = false;
    ContentType type = ContentType::Text;
    std::wstring file;
    std::wstring text;
    std::wstring ext;
    bool fractional = false;
    double x = 0.5;
    double y = 0.85;
    double w = 0.25;
    double h = 0.25;
    double fontFrac = 0.035;
    std::wstring color = L"#FFFFFFFF";
    bool colorSet = false;
    int glass = -1;
    LookValues look = kNoOwnLook;
    int opacity = 100;
    std::wstring player;
    std::wstring font;
    bool mute = true;
    double rot = 0;
    bool stretch = false;
    bool behind = false;
    std::wstring retro;
    bool sharp = false;
    int lines = 4;
    std::wstring autoColor;
    int hidden = 0;
    std::wstring anim;
};

namespace clockkit { struct ArtState; }

struct WidgetRuntime {
    wux::FrameworkElement container{nullptr};
    wuxc::TextBlock text{nullptr};
    wuxc::StackPanel art{nullptr};
    std::wstring artShown;
    std::shared_ptr<clockkit::ArtState> artState;
    double fontPx = 0;
    wuxc::Image image{nullptr};
    wuxc::MediaPlayerElement video{nullptr};
    wss::IRandomAccessStream stream{nullptr};
    wf::IAsyncAction imageOp{nullptr};
    FILETIME lastWrite{};
    bool loaded = false;
};

struct PositionOverride {
    bool valid = false;
    double x = 0.5;
    double y = 0.5;
    double w = 0;
    double h = 0;
};

struct ElementSpec {
    std::wstring match;
    bool hide = false;
    bool move = false;
    double x = 0.5;
    double y = 0.5;
    double shiftX = 0;  // DIP
    int opacity = 100;
};

struct AppliedElement {
    wux::FrameworkElement el{nullptr};
    wux::Visibility vis = wux::Visibility::Visible;
    wuxm::Transform tr{nullptr};
    double dx = 0, dy = 0;  // how far this mod has moved it
    bool hard = false;
    double opacity = 1.0;
    bool hitTest = true;
    wuxm::RectangleGeometry clip{nullptr};
    wuxm::Brush fg{nullptr};
    bool faded = false;
};


std::atomic<HWND> g_coreWindow{nullptr};
std::atomic<HHOOK> g_getMessageHook{nullptr};
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<bool> g_settingsDirty{false};

wuxc::Grid g_lockRootGrid{nullptr};
std::vector<wux::FrameworkElement> g_hiddenWidgetElements;

std::vector<WidgetSpec> g_specs;
std::vector<WidgetRuntime> g_runtime;
std::vector<ElementSpec> g_elemSpecs;
std::vector<AppliedElement> g_applied;
int g_elemLogAttempts = 0;
int g_pinLogged = 0;
std::wstring g_pinLast;
int g_topLogCount = 0;
std::wstring g_topLast;

struct HiddenOriginal {
    wux::FrameworkElement el{nullptr};
    double opacity = 1.0;
};
struct MirrorCopies {
    std::wstring key;
    std::vector<wuxc::TextBlock> tbs;
};
std::vector<HiddenOriginal> g_mirrorHidden;
std::vector<MirrorCopies> g_mirrorCopies;
wuxc::Canvas g_mirrorCanvas{nullptr};

bool g_cfgLoaded = false;
bool g_cfgExists = false;
FILETIME g_cfgWrite{};
bool g_posExists = false;
FILETIME g_posWrite{};
int g_widgetCount = 0;

ULONGLONG g_lastRefreshTick = 0;
ULONGLONG g_lastScanTick = 0;

bool g_clockLogged = false;
int g_clockLogAttempts = 0;


bool GetFileWriteTime(const std::wstring& path, FILETIME& out) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data)) {
        return false;
    }
    out = data.ftLastWriteTime;
    return true;
}

bool FileTimeChanged(const FILETIME& a, const FILETIME& b) {
    return a.dwLowDateTime != b.dwLowDateTime || a.dwHighDateTime != b.dwHighDateTime;
}

bool ReadFileBytes(const std::wstring& path, std::vector<BYTE>& out, ULONGLONG maxBytes, std::wstring& error) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        if (err == ERROR_ACCESS_DENIED) {
            error = L"Access denied. Keep files in C:\\Windhawk\\lockwidget and run Setup-LockWidget.ps1";
        } else if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
            error = L"File not found: " + path;
        } else {
            error = L"Cannot open file (error " + std::to_wstring(err) + L")";
        }
        DiagLog(L"ReadFileBytes: %s", error.c_str());
        return false;
    }

    LARGE_INTEGER size{};
    if (!GetFileSizeEx(hFile, &size) || size.QuadPart <= 0 || (ULONGLONG)size.QuadPart > maxBytes) {
        CloseHandle(hFile);
        error = L"File is empty or too large";
        DiagLog(L"ReadFileBytes: %s (%s)", error.c_str(), path.c_str());
        return false;
    }

    out.resize((size_t)size.QuadPart);
    size_t total = 0;
    while (total < out.size()) {
        DWORD read = 0;
        DWORD chunk = (DWORD)std::min<size_t>(out.size() - total, 16 * 1024 * 1024);
        if (!ReadFile(hFile, out.data() + total, chunk, &read, nullptr) || read == 0) {
            break;
        }
        total += read;
    }
    CloseHandle(hFile);
    out.resize(total);

    if (total == 0) {
        error = L"Could not read file contents";
        return false;
    }
    return true;
}

std::wstring ReadTextFileUtf8(const std::wstring& path, std::wstring& error) {
    std::vector<BYTE> buf;
    if (!ReadFileBytes(path, buf, 64 * 1024, error)) {
        return L"";
    }
    size_t offset = 0;
    if (buf.size() >= 3 && buf[0] == 0xEF && buf[1] == 0xBB && buf[2] == 0xBF) {
        offset = 3;
    }
    int wideLen = MultiByteToWideChar(CP_UTF8, 0, (LPCCH)buf.data() + offset, (int)(buf.size() - offset), nullptr, 0);
    if (wideLen <= 0) return L"";
    std::wstring wide(wideLen, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, (LPCCH)buf.data() + offset, (int)(buf.size() - offset), wide.data(), wideLen);
    return wide;
}

wss::IRandomAccessStream MakeMemoryStream(const std::vector<BYTE>& bytes) {
    winrt::com_ptr<IStream> memStream;
    memStream.attach(SHCreateMemStream(bytes.data(), (UINT)bytes.size()));
    if (!memStream) {
        winrt::throw_hresult(E_OUTOFMEMORY);
    }
    void* raw = nullptr;
    winrt::check_hresult(CreateRandomAccessStreamOverStream(
        memStream.get(), BSOS_DEFAULT, winrt::guid_of<wss::IRandomAccessStream>(), &raw));
    return wss::IRandomAccessStream{raw, winrt::take_ownership_from_abi};
}

winrt::hstring VideoMimeType(const std::wstring& ext) {
    if (ext == L"wmv") return L"video/x-ms-wmv";
    if (ext == L"mov") return L"video/quicktime";
    if (ext == L"avi") return L"video/avi";
    if (ext == L"webm") return L"video/webm";
    return L"video/mp4";
}

bool IsClear(const std::wstring& color) { return _wcsicmp(color.c_str(), L"clear") == 0; }

winrt::Windows::UI::Color ParseArgbHex(const std::wstring& hex) {
    std::wstring h = IsClear(hex) ? L"#FFFFFFFF" : hex;
    if (!h.empty() && h[0] == L'#') h = h.substr(1);
    while (h.size() < 8) h = L"F" + h;
    auto hx = [&](int pos) -> uint8_t {
        return (uint8_t)wcstoul(h.substr(pos, 2).c_str(), nullptr, 16);
    };
    winrt::Windows::UI::Color c{};
    c.A = hx(0);
    c.R = hx(2);
    c.G = hx(4);
    c.B = hx(6);
    return c;
}

bool HasOwnColor(const std::wstring& hex, bool flagged) {
    const auto c = ParseArgbHex(hex);
    return IsClear(hex) || flagged || c.A != 255 || c.R != 255 || c.G != 255 || c.B != 255;
}


std::wstring ContentDir() {
    size_t slash = g_settings.contentPath.find_last_of(L"\\/");
    return (slash == std::wstring::npos) ? L"" : g_settings.contentPath.substr(0, slash + 1);
}

std::wstring ResolvePath(const std::wstring& file) {
    if (file.size() > 1 && (file[1] == L':' || (file[0] == L'\\' && file[1] == L'\\'))) {
        return file;
    }
    return ContentDir() + file;
}

void DiagLog(PCWSTR fmt, ...) {
    WCHAR buf[1024];
    va_list ap;
    va_start(ap, fmt);
    wvsprintfW(buf, fmt, ap);
    va_end(ap);
    Wh_Log(L"%s", buf);

    if (g_settings.contentPath.empty()) return;
    std::wstring path = ContentDir() + L"diag.log";
    HANDLE h = CreateFileW(path.c_str(), FILE_APPEND_DATA | FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    LARGE_INTEGER size{};
    if (GetFileSizeEx(h, &size) && size.QuadPart < 400 * 1024) {
        char utf8[4096];
        std::wstring line = buf;
        line += L"\r\n";
        int n = WideCharToMultiByte(CP_UTF8, 0, line.c_str(), (int)line.size(), utf8, sizeof(utf8), nullptr, nullptr);
        DWORD written = 0;
        if (n > 0) WriteFile(h, utf8, (DWORD)n, &written, nullptr);
    }
    CloseHandle(h);
}

std::wstring Trim(const std::wstring& s) {
    size_t b = 0;
    size_t e = s.size();
    while (b < e && iswspace(s[b])) b++;
    while (e > b && iswspace(s[e - 1])) e--;
    return s.substr(b, e - b);
}

double Clamp01(double v) {
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}

double ParseFraction(const std::wstring& s) {
    double value = 0;
    double scale = 0.1;
    bool afterDot = false;
    for (wchar_t c : s) {
        if (c == L'.' || c == L',') {
            afterDot = true;
            continue;
        }
        if (c < L'0' || c > L'9') continue;
        if (!afterDot) {
            value = value * 10 + (c - L'0');
        } else {
            value += (c - L'0') * scale;
            scale /= 10;
        }
    }
    return value;
}

double ParseSigned(const std::wstring& s) {
    double v = ParseFraction(s);
    return (!s.empty() && s[0] == L'-') ? -v : v;
}

std::wstring ExpandBuiltins(const std::wstring& in, bool xml);

std::wstring ExpandClock(const std::wstring& in, bool xml = false) {
    if (in.find(L'{') == std::wstring::npos) return in;
    bool dots = in.rfind(L"{dots}", 0) == 0;
    std::wstring s = dots ? in.substr(6) : in;
    SYSTEMTIME t;
    GetLocalTime(&t);
    auto pad = [](int v) { return (v < 10 ? L"0" : L"") + std::to_wstring(v); };
    auto date = [&](PCWSTR format) {
        wchar_t buf[64] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, format, buf, 64, nullptr);
        return std::wstring(buf);
    };
    int h12 = t.wHour % 12 ? t.wHour % 12 : 12;
    const std::pair<PCWSTR, std::wstring> tokens[] = {
        {L"{HH}", pad(t.wHour)},     {L"{H}", std::to_wstring(t.wHour)},
        {L"{hh}", pad(h12)},         {L"{h}", std::to_wstring(h12)},
        {L"{mm}", pad(t.wMinute)},   {L"{ss}", pad(t.wSecond)},
        {L"{tt}", t.wHour < 12 ? L"AM" : L"PM"},
        {L"{dddd}", date(L"dddd")},  {L"{ddd}", date(L"ddd")},  {L"{d}", std::to_wstring(t.wDay)},
        {L"{MMMM}", date(L"MMMM")},  {L"{MMM}", date(L"MMM")},  {L"{yyyy}", std::to_wstring(t.wYear)},
    };
    for (auto& [key, value] : tokens) {
        for (size_t i = s.find(key); i != std::wstring::npos; i = s.find(key, i + value.size())) {
            s.replace(i, wcslen(key), value);
        }
    }
    s = ExpandBuiltins(s, xml);
    if (!dots) return s;

    static const unsigned char kDigits[10][7] = {
        {14, 17, 19, 21, 25, 17, 14}, {4, 12, 4, 4, 4, 4, 14},     {14, 17, 1, 2, 4, 8, 31},
        {31, 2, 4, 2, 1, 17, 14},     {2, 6, 10, 18, 31, 2, 2},    {31, 16, 30, 1, 1, 17, 14},
        {6, 8, 16, 30, 17, 17, 14},   {31, 1, 2, 4, 8, 8, 8},      {14, 17, 17, 14, 17, 17, 14},
        {14, 17, 17, 15, 1, 2, 12}};
    std::wstring out;
    for (int row = 0; row < 7; row++) {
        for (wchar_t c : s) {
            int bits = 0, width = 0;
            if (c >= L'0' && c <= L'9') bits = kDigits[c - L'0'][row], width = 5;
            else if (c == L':') bits = row == 2 || row == 4, width = 1;
            else continue;
            for (int x = width - 1; x >= 0; x--) out += (bits >> x) & 1 ? L"\u25CF\u00A0" : L"\u00A0\u00A0";
            out += L"\u00A0\u00A0";
        }
        if (row < 6) out += L'\n';
    }
    return out;
}

std::wstring UnescapeText(const std::wstring& s) {
    std::wstring r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'\\' && i + 1 < s.size()) {
            wchar_t n = s[i + 1];
            if (n == L'n') {
                r += L'\n';
                i++;
                continue;
            }
            if (n == L'\\') {
                r += L'\\';
                i++;
                continue;
            }
        }
        r += s[i];
    }
    return r;
}

void ParseWidgetsFile(const std::wstring& text, std::vector<WidgetSpec>& out,
                      std::vector<ElementSpec>& outEl) {
    bool inWidget = false;
    bool inElement = false;
    bool enabled = true;
    WidgetSpec cur;
    ElementSpec curEl;

    auto flush = [&]() {
        if (inElement) {
            if (enabled && !curEl.match.empty() && (curEl.hide || curEl.move || curEl.opacity < 100)) {
                if (curEl.match == L"@status") {
                    ElementSpec net = curEl, bat = curEl;
                    net.match = L"@network";
                    bat.match = L"@battery";
                    net.shiftX = -44.5;
                    bat.shiftX = 19.2;
                    outEl.push_back(net);
                    outEl.push_back(bat);
                } else {
                    outEl.push_back(curEl);
                }
            }
            return;
        }
        if (!inWidget || !enabled) return;
        if (cur.file.empty() && cur.text.empty()) return;
        cur.ext = LowerExtension(cur.file);
        cur.type = cur.file.empty() ? ContentType::Text : DetectContentType(L"auto", cur.ext);
        out.push_back(cur);
    };

    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = Trim(text.substr(start, end - start));
        start = end + 1;

        if (line.empty() || line[0] == L'#' || line[0] == L';') continue;

        if (_wcsicmp(line.c_str(), L"[widget]") == 0) {
            flush();
            cur = WidgetSpec();
            cur.fractional = true;
            inWidget = true;
            inElement = false;
            enabled = true;
            continue;
        }
        if (_wcsicmp(line.c_str(), L"[element]") == 0) {
            flush();
            curEl = ElementSpec();
            inElement = true;
            inWidget = false;
            enabled = true;
            continue;
        }
        if (!inWidget && !inElement) continue;

        size_t eq = line.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring key = Trim(line.substr(0, eq));
        for (auto& c : key) c = (wchar_t)towlower(c);
        std::wstring val = Trim(line.substr(eq + 1));

        if (inElement) {
            if (key == L"match") curEl.match = val;
            else if (key == L"hide") curEl.hide = (val != L"0");
            else if (key == L"x") { curEl.x = Clamp01(ParseFraction(val)); curEl.move = true; }
            else if (key == L"y") { curEl.y = Clamp01(ParseFraction(val)); curEl.move = true; }
            else if (key == L"enabled") enabled = (val != L"0");
            else if (key == L"opacity") curEl.opacity = std::clamp((int)ParseSigned(val), 0, 100);
            continue;
        }

        if (key == L"file") cur.file = val;
        else if (key == L"text") cur.text = UnescapeText(val);
        else if (key == L"x") cur.x = Clamp01(ParseFraction(val));
        else if (key == L"y") cur.y = Clamp01(ParseFraction(val));
        else if (key == L"w") cur.w = Clamp01(ParseFraction(val));
        else if (key == L"h") cur.h = Clamp01(ParseFraction(val));
        else if (key == L"size") cur.fontFrac = Clamp01(ParseFraction(val));
        else if (key == L"color") cur.color = val;
        else if (key == L"colorset") cur.colorSet = (val != L"0");
        else if (key == L"glass") cur.glass = std::clamp((int)ParseSigned(val), -1, 200);
        else if (key == L"font") cur.font = val;
        else if (key == L"retro") cur.retro = val;
        else if (key == L"player") cur.player = val;
        else if (key == L"corners") cur.sharp = (val == L"sharp");
        else if (key == L"lines") cur.lines = (std::max)(1, (std::min)(7, _wtoi(val.c_str())));
        else if (key == L"autocolor") cur.autoColor = val;
        else if (key == L"hidden") cur.hidden = _wtoi(val.c_str());
        else if (key == L"mute") cur.mute = (val != L"0");
        else if (key == L"anim") cur.anim = val;
        else if (key == L"rot") cur.rot = ParseSigned(val);
        else if (key == L"stretch") cur.stretch = (val != L"0");
        else if (key == L"back") cur.behind = (val != L"0");
        else if (key == L"enabled") enabled = (val != L"0");
        else if (key == L"opacity") cur.opacity = std::clamp((int)ParseSigned(val), 0, 100);
        else {
            for (int i = 0; i < kLookCount; i++) {
                if (key == kLookFields[i].key) cur.look[i] = std::clamp((int)ParseSigned(val), -1, LookMax(i));
            }
        }
    }
    flush();
}

// Where the lock screen really had Windows' own parts. LockApp measures them and may only write to its
// own package folder; the editor runs as the same user and reads the file from there.
constexpr PCWSTR kPartsFile = L"\\lockwidget-parts.txt";
const PCWSTR kMeasuredParts[] = {L"@clock", L"@date", L"add widgets", L"@media", L"@network", L"@battery",
                                 L"@status", L"@pin"};
using PartBox = std::array<int, 5>;  // center x, center y, width, height, font size (0: not a text), all in DIP

struct LockParts {
    int screenW = 0, screenH = 0;  // DIP
    std::map<std::wstring, PartBox> boxes;
};

bool ReadLockParts(const std::wstring& path, LockParts& out) {
    std::wstring error;
    const std::wstring text = ReadTextFileUtf8(path, error);
    LockParts next;
    for (size_t start = 0; start < text.size();) {
        const size_t end = std::min(text.find(L'\n', start), text.size());
        const std::wstring line = text.substr(start, end - start);
        start = end + 1;
        const size_t eq = line.find(L'=');
        if (eq == std::wstring::npos) continue;
        PartBox box{};
        const int count = swscanf(line.c_str() + eq + 1, L"%d,%d,%d,%d,%d", &box[0], &box[1], &box[2], &box[3], &box[4]);
        if (line.substr(0, eq) == L"screen" && count == 2) next.screenW = box[0], next.screenH = box[1];
        else if (count >= 4 && box[2] > 0 && box[3] > 0) next.boxes[line.substr(0, eq)] = box;
    }
    if (!error.empty() || next.screenW < 1 || next.screenH < 1) return false;
    out = std::move(next);
    return true;
}

bool ReadLegacyPosition(const std::wstring& path, PositionOverride& out) {
    std::wstring error;
    std::wstring text = ReadTextFileUtf8(path, error);
    if (!error.empty()) return false;

    PositionOverride next;
    bool gotX = false;
    bool gotY = false;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = Trim(text.substr(start, end - start));
        start = end + 1;

        size_t eq = line.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring key = Trim(line.substr(0, eq));
        for (auto& c : key) c = (wchar_t)towlower(c);
        double d = Clamp01(ParseFraction(line.substr(eq + 1)));

        if (key == L"x") { next.x = d; gotX = true; }
        else if (key == L"y") { next.y = d; gotY = true; }
        else if (key == L"w") { next.w = d; }
        else if (key == L"h") { next.h = d; }
    }
    next.valid = gotX && gotY;
    out = next;
    return true;
}

WidgetSpec BuildLegacySpec(const PositionOverride& pos) {
    WidgetSpec s;
    s.legacy = true;
    s.file = g_settings.contentPath;
    s.ext = g_settings.extension;
    s.type = g_settings.contentType;
    s.color = g_settings.fontColorHex;
    s.mute = g_settings.muteVideo;
    if (pos.valid) {
        s.fractional = true;
        s.x = pos.x;
        s.y = pos.y;
        s.w = pos.w;
        s.h = pos.h;
    }
    return s;
}

std::wstring SettingsBlocks() {
    auto get = [](PCWSTR list, int i, PCWSTR key) {
        return std::wstring(WindhawkUtils::StringSetting::make(L"%s[%d].%s", list, i, key).get());
    };
    std::wstring out;
    for (int i = 0; i < 64; i++) {
        const std::wstring match = get(L"elements", i, L"match");
        if (match.empty()) break;
        out += L"\n[element]\nmatch=" + match + L"\n";
        for (PCWSTR key : {L"x", L"y"}) {
            const std::wstring value = get(L"elements", i, key);
            if (!value.empty()) out += std::wstring(key) + L"=" + value + L"\n";
        }
        for (PCWSTR key : {L"hide", L"opacity"}) {
            out += std::wstring(key) + L"=" + std::to_wstring(Wh_GetIntSetting(L"elements[%d].%s", i, key)) + L"\n";
        }
    }
    return out;
}

bool RefreshConfig() {
    std::wstring dir = ContentDir();
    std::wstring cfgPath = dir + L"widgets.txt";
    std::wstring posPath = dir + L"widget-position.txt";

    FILETIME cfgTime{};
    FILETIME posTime{};
    bool cfgExists = GetFileWriteTime(cfgPath, cfgTime);
    bool posExists = GetFileWriteTime(posPath, posTime);

    if (g_cfgLoaded && cfgExists == g_cfgExists && posExists == g_posExists &&
        (!cfgExists || !FileTimeChanged(cfgTime, g_cfgWrite)) &&
        (!posExists || !FileTimeChanged(posTime, g_posWrite))) {
        return false;
    }

    std::vector<WidgetSpec> specs;
    std::vector<ElementSpec> elems;
    if (cfgExists) {
        std::wstring error;
        std::wstring text = ReadTextFileUtf8(cfgPath, error);
        if (!error.empty()) return false;
        ParseWidgetsFile(text + SettingsBlocks(), specs, elems);
        DiagLog(L"Loaded %d widget(s) from widgets.txt.", (int)specs.size());
    } else {
        PositionOverride pos;
        if (posExists && !ReadLegacyPosition(posPath, pos)) return false;
        ParseWidgetsFile(SettingsBlocks(), specs, elems);
        if (specs.empty()) specs.push_back(BuildLegacySpec(pos));
    }

    g_specs = std::move(specs);
    g_elemSpecs = std::move(elems);
    if (ClockKitActive()) {
        for (PCWSTR match : {L"@clock", L"@date"}) {
            ElementSpec hide;
            hide.match = match;
            hide.hide = true;
            g_elemSpecs.push_back(hide);
        }
    }
    g_cfgLoaded = true;
    g_cfgExists = cfgExists;
    g_cfgWrite = cfgTime;
    g_posExists = posExists;
    g_posWrite = posTime;
    return true;
}


bool IsOurWidget(const wux::DependencyObject& node) {
    if (auto fe = node.try_as<wux::FrameworkElement>()) {
        std::wstring_view name{fe.Name()};
        if (name.starts_with(L"Windhawk") && name.ends_with(L"ClockContainer")) return true;
    }
    for (auto& rt : g_runtime) {
        if (rt.container && node == rt.container) return true;
    }
    if (g_mirrorCanvas && node == g_mirrorCanvas) return true;
    return false;
}

struct Metrics {
    double winW = 0;
    double winH = 0;
    double gridW = 0;
    double gridH = 0;
    double gridX = 0;
    double gridY = 0;
};

Metrics GetMetrics(const wux::Window& window) {
    Metrics m;
    try {
        auto bounds = window.Bounds();
        m.winW = bounds.Width;
        m.winH = bounds.Height;
        if (g_lockRootGrid) {
            m.gridW = g_lockRootGrid.ActualWidth();
            m.gridH = g_lockRootGrid.ActualHeight();
            try {
                auto origin = g_lockRootGrid.TransformToVisual(window.Content())
                                  .TransformPoint(wf::Point{0, 0});
                m.gridX = origin.X;
                m.gridY = origin.Y;
            } catch (...) {
            }
        }
    } catch (...) {
    }
    if (m.winW < 1 || m.winH < 1) {
        m.winW = m.gridW;
        m.winH = m.gridH;
        m.gridX = 0;
        m.gridY = 0;
    }
    if (m.gridW < 1 || m.gridH < 1) {
        m.gridW = m.winW;
        m.gridH = m.winH;
    }
    return m;
}

namespace wu = winrt::Windows::UI;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;

enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX = 2,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY = 3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ = 4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW = 5,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4 = 6,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES = 7,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE = 8,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3 = 9,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4 = 10
};

struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT __stdcall GetEffectId(GUID* id) noexcept = 0;
    virtual HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept = 0;
    virtual HRESULT __stdcall GetPropertyCount(UINT* count) noexcept = 0;
    virtual HRESULT __stdcall GetProperty(UINT index, void** value) noexcept = 0;
    virtual HRESULT __stdcall GetSource(UINT index, void** source) noexcept = 0;
    virtual HRESULT __stdcall GetSourceCount(UINT* count) noexcept = 0;
};

namespace winrt::impl {
    template <>
    inline constexpr winrt::guid guid_v<IGraphicsEffectD2D1Interop>{
        0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
    };
}

static constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69, 0x2fe6, 0x4ac9, { 0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5 }
};
static constexpr GUID kClsidD2D1ColorMatrix = {
    0x921f03d6, 0x641c, 0x47df, { 0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11 }
};
static constexpr GUID kClsidD2D1Composite = {
    0x48fc9f51, 0xf6ac, 0x48f1, { 0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d }
};

namespace clockkit {
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxd = winrt::Windows::UI::Xaml::Documents;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wu = winrt::Windows::UI;

struct StackedSettings {
    std::wstring variant;
    int rowSpacing;
    int minuteOpacity;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
    bool clear;
};

struct FlapSettings {
    int cornerRadius;
    bool showSplitSeam;
    bool hasCustomDigitColor;
    wu::Color digitColor;
};

struct ClearlineSettings {
    std::wstring fontWeight;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
    int verticalStretch;
    bool clear;
};

struct HudSettings {
    std::wstring colorPreset;
    std::wstring frameColor, digitColor, accentColor, secondsColor, glowColor;
    bool showHeaderBar;
    int chassisOpacity;
};

struct TerminalSettings {
    std::wstring colorPreset;
    bool showPromptBar;
    bool showGlow;
    int cardOpacity;
};

struct ModSettings {
    std::wstring clockStyle;
    std::wstring timeFormat;
    bool showSeconds;
    int glassOpacity;
    int clockFontSize;
    int verticalOffset;
    std::wstring clockAlignment;
    bool hideDefaultWidgets;
    bool showDateCapsule;
    bool showBatteryStatus;
    StackedSettings stacked;
    FlapSettings flap;
    ClearlineSettings clearline;
    HudSettings hud;
    TerminalSettings terminal;
    Look look;
} g_settings;

inline bool IsStackedStyle(const std::wstring& style) {
    return style == L"stacked";
}

inline bool IsGlassStyle(const std::wstring& style) {
    return style == L"glassCutout" ||
           style == L"glassTower" ||
           style == L"glassPinstripe";
}

std::vector<std::pair<std::wstring, std::wstring>> ReadClockOverrides() {
    std::vector<std::pair<std::wstring, std::wstring>> out;
    std::wstring error, text = ReadTextFileUtf8(ContentDir() + L"clock-settings.txt", error);
    if (!error.empty()) return out;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        size_t eq = line.find(L'=');
        if (eq != std::wstring::npos) out.emplace_back(line.substr(0, eq), line.substr(eq + 1));
    }
    return out;
}

[[clang::no_destroy]] std::vector<std::pair<std::wstring, std::wstring>> g_overrides;

inline const std::wstring* FindOverride(PCWSTR name) {
    for (auto& [key, value] : g_overrides) {
        if (key == name) return &value;
    }
    return nullptr;
}

Look GlobalLook(const std::vector<std::pair<std::wstring, std::wstring>>& saved) {
    Look look;
    for (auto& [key, value] : saved) {
        for (int i = 0; i < kLookCount; i++) {
            if (key == std::wstring(L"look.") + kLookFields[i].key) {
                look.v[i] = std::clamp(_wtoi(value.c_str()), 0, LookMax(i));
            }
        }
    }
    return look;
}

inline int ReadIntSetting(PCWSTR name) {
    const std::wstring* value = FindOverride(name);
    return _wtoi(value ? value->c_str() : DefaultSetting(name).c_str());
}

inline std::wstring ReadStringSetting(const wchar_t* name, const wchar_t* fallback = L"") {
    if (const std::wstring* value = FindOverride(name)) return *value;
    return DefaultSetting(name, fallback);
}

inline int HexCharToInt(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
}

inline bool TryParseHexColor(const std::wstring& input, wu::Color& outColor) {
    if (input.empty()) return false;
    std::wstring hex = (input[0] == L'#') ? input.substr(1) : input;
    if (hex.size() == 3) {
        int r = HexCharToInt(hex[0]);
        int g = HexCharToInt(hex[1]);
        int b = HexCharToInt(hex[2]);
        if (r < 0 || g < 0 || b < 0) return false;
        outColor = wu::ColorHelper::FromArgb(255, (uint8_t)(r * 17), (uint8_t)(g * 17), (uint8_t)(b * 17));
        return true;
    }
    if (hex.size() != 6 && hex.size() != 8) return false;
    uint8_t bytes[4] = { 255, 0, 0, 0 };
    size_t offset = (hex.size() == 8) ? 0 : 1;
    for (size_t i = 0; i < hex.size(); i += 2) {
        int hi = HexCharToInt(hex[i]);
        int lo = HexCharToInt(hex[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes[offset + (i / 2)] = (uint8_t)((hi << 4) | lo);
    }
    outColor = wu::ColorHelper::FromArgb(bytes[0], bytes[1], bytes[2], bytes[3]);
    return true;
}

inline bool ResolveColorSetting(const std::wstring& input, wu::Color& outColor) {
    if (input.empty() || input == L"default") return false;

    static constexpr struct { PCWSTR name; uint8_t r, g, b; } kPalette[] = {
        {L"white", 255, 255, 255}, {L"black", 18, 18, 18},    {L"silver", 200, 208, 216},
        {L"red", 239, 68, 68},     {L"orange", 249, 115, 22}, {L"yellow", 250, 204, 21},
        {L"cyan", 0, 245, 255},    {L"blue", 96, 165, 250},   {L"green", 0, 255, 136},
        {L"amber", 255, 176, 0},   {L"coral", 255, 90, 95},   {L"magenta", 255, 59, 154},
        {L"violet", 167, 139, 250},
    };
    for (const auto& entry : kPalette) {
        if (input == entry.name) {
            outColor = wu::ColorHelper::FromArgb(255, entry.r, entry.g, entry.b);
            return true;
        }
    }
    return TryParseHexColor(input, outColor);
}

inline winrt::Windows::UI::Text::FontWeight ResolveFontWeight(
    const std::wstring& key,
    winrt::Windows::UI::Text::FontWeight fallback)
{
    if (key == L"thin") return winrt::Windows::UI::Text::FontWeights::Thin();
    if (key == L"light") return winrt::Windows::UI::Text::FontWeights::Light();
    if (key == L"normal") return winrt::Windows::UI::Text::FontWeights::Normal();
    if (key == L"semibold") return winrt::Windows::UI::Text::FontWeights::SemiBold();
    if (key == L"bold") return winrt::Windows::UI::Text::FontWeights::Bold();
    return fallback;
}

bool DetectSystemIs12Hour() {
    WCHAR fmt[64] = {0};
    if (GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SSHORTTIME, fmt, ARRAYSIZE(fmt)) > 0 ||
        GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_STIMEFORMAT, fmt, ARRAYSIZE(fmt)) > 0) {
        bool inQuote = false;
        for (size_t i = 0; fmt[i] != L'\0'; ++i) {
            if (fmt[i] == L'\'') {
                inQuote = !inQuote;
                continue;
            }
            if (inQuote) continue;
            if (fmt[i] == L'H') return false;
            if (fmt[i] == L'h') return true;
        }
    }
    return false;
}

inline int ReadClampedSetting(PCWSTR name, int low, int high) {
    int value = ReadIntSetting(name);
    return value < low ? low : value > high ? high : value;
}

inline std::wstring ReadChoiceSetting(PCWSTR name, PCWSTR fallback,
                                      std::initializer_list<PCWSTR> allowed) {
    std::wstring value = ReadStringSetting(name, fallback);
    for (PCWSTR option : allowed) {
        if (value == option) return value;
    }
    return fallback;
}

inline std::wstring ResolveClockStyle(const std::wstring& stored, std::wstring& variant) {
    static constexpr struct { PCWSTR stored; PCWSTR id; PCWSTR variant; } kStyles[] = {
        {L"glassCutout", L"glassCutout", L""},
        {L"glassPinstripe", L"glassPinstripe", L""},
        {L"glassTower", L"glassTower", L""},
        {L"stacked", L"stacked", L""},
        {L"blockTerminal", L"blockTerminal", L""},
        {L"flapGlass", L"flapGlass", L""},
        {L"flapClassic", L"flapClassic", L""},
        {L"clearline", L"clearline", L""},
        {L"neonHud", L"neonHud", L""},
        {L"defaultOnly", L"defaultOnly", L""},
        {L"macosStencil", L"glassCutout", L""},
        {L"macosRails", L"glassPinstripe", L""},
        {L"macosTall", L"glassTower", L""},
        {L"vertical", L"stacked", L""},
        {L"verticalBahnschrift", L"stacked", L"bahnschrift"},
        {L"verticalSegoe", L"stacked", L"segoe"},
        {L"verticalImpact", L"stacked", L"impact"},
        {L"ansiShadow", L"blockTerminal", L""},
        {L"flip", L"flapGlass", L""},
        {L"vintage", L"flapClassic", L""},
        {L"macos", L"clearline", L""},
        {L"aura", L"clearline", L""},
        {L"cyberpunk", L"neonHud", L""},
    };
    for (const auto& entry : kStyles) {
        if (stored == entry.stored) {
            variant = entry.variant;
            return entry.id;
        }
    }
    return L"defaultOnly";
}

inline int DefaultClockSize(const std::wstring& style) {
    if (style == L"clearline") return 95;
    if (style == L"glassTower") return 100;
    if (IsGlassStyle(style)) return 90;
    if (style == L"flapGlass" || style == L"flapClassic") return 140;
    if (style == L"blockTerminal" || IsStackedStyle(style)) return 155;
    return 165;
}

void LoadSettings() {
    ModSettings& s = g_settings;
    g_overrides = ReadClockOverrides();
    s.look = GlobalLook(g_overrides);

    std::wstring legacyVariant;
    s.clockStyle = ResolveClockStyle(ReadStringSetting(L"clockStyle", L"defaultOnly"), legacyVariant);
    const bool stacked = IsStackedStyle(s.clockStyle);
    const bool clearline = s.clockStyle == L"clearline";
    const bool glass = IsGlassStyle(s.clockStyle);
    const bool flap = s.clockStyle == L"flapGlass" || s.clockStyle == L"flapClassic";

    s.timeFormat = ReadChoiceSetting(L"timeFormat", L"auto", {L"24h", L"12h"});
    if (s.timeFormat == L"auto") s.timeFormat = DetectSystemIs12Hour() ? L"12h" : L"24h";

    const std::wstring seconds = ReadStringSetting(L"showSeconds", L"auto");
    if (seconds == L"on" || seconds == L"1") {
        s.showSeconds = !stacked;
    } else if (seconds == L"off" || seconds == L"0") {
        s.showSeconds = false;
    } else {
        s.showSeconds = !(stacked || clearline || glass || flap);
    }

    s.glassOpacity = ReadClampedSetting(L"flapSettings.glassOpacity", 0, 255);

    int size = ReadIntSetting(L"clockFontSize");
    if (size <= 0) size = DefaultClockSize(s.clockStyle);
    s.clockFontSize = size < 20 ? 20 : size > 300 ? 300 : size;

    s.verticalOffset = ReadClampedSetting(L"verticalOffset", -200, 400);

    s.clockAlignment = ReadChoiceSetting(L"clockAlignment", L"auto",
                                         {L"topCenter", L"center", L"bottomLeft", L"left", L"right"});
    if (s.clockAlignment == L"auto") {
        s.clockAlignment = clearline ? L"bottomLeft" : glass ? L"topCenter" : L"center";
    }

    s.hideDefaultWidgets = ReadIntSetting(L"hideDefaultWidgets") != 0;
    s.showDateCapsule = ReadIntSetting(L"showDateCapsule") != 0;
    s.showBatteryStatus = ReadIntSetting(L"showBatteryStatus") != 0;

    s.stacked.variant = ReadChoiceSetting(L"stackedSettings.variant", L"bahnschrift", {L"segoe", L"impact"});
    if (!legacyVariant.empty() && s.stacked.variant == L"bahnschrift") s.stacked.variant = legacyVariant;
    s.stacked.rowSpacing = ReadClampedSetting(L"stackedSettings.rowSpacing", -60, 120);
    s.stacked.minuteOpacity = ReadIntSetting(L"stackedSettings.minuteOpacity");
    if (s.stacked.minuteOpacity != 0) {
        s.stacked.minuteOpacity = ReadClampedSetting(L"stackedSettings.minuteOpacity", 10, 100);
    }
    s.stacked.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"stackedSettings.textColor", L"default"), s.stacked.textColor);
    s.stacked.fontFamily = ReadStringSetting(L"stackedSettings.fontFamily", L"default");
    if (s.stacked.fontFamily == L"default") s.stacked.fontFamily.clear();
    s.stacked.showShadow = ReadIntSetting(L"stackedSettings.showShadow") != 0;
    s.stacked.liquidGlass = ReadClampedSetting(L"stackedSettings.liquidGlass", 0, 200);
    s.stacked.clear = IsClear(ReadStringSetting(L"stackedSettings.textColor", L"default"));

    s.flap.cornerRadius = ReadClampedSetting(L"flapSettings.cornerRadius", -1, 48);
    s.flap.showSplitSeam = ReadIntSetting(L"flapSettings.showSplitSeam") != 0;
    s.flap.hasCustomDigitColor =
        ResolveColorSetting(ReadStringSetting(L"flapSettings.digitColor", L"default"), s.flap.digitColor);

    s.clearline.fontWeight = ReadChoiceSetting(L"clearlineSettings.fontWeight", L"default",
                                               {L"thin", L"light", L"normal", L"semibold", L"bold"});
    s.clearline.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"clearlineSettings.textColor", L"default"), s.clearline.textColor);
    s.clearline.fontFamily = ReadStringSetting(L"clearlineSettings.fontFamily", L"default");
    if (s.clearline.fontFamily == L"default") s.clearline.fontFamily.clear();
    s.clearline.showShadow = ReadIntSetting(L"clearlineSettings.showShadow") != 0;
    s.clearline.liquidGlass = ReadClampedSetting(L"clearlineSettings.liquidGlass", -1, 200);
    s.clearline.verticalStretch = ReadIntSetting(L"clearlineSettings.verticalStretch") == 0
        ? 175
        : ReadClampedSetting(L"clearlineSettings.verticalStretch", 100, 240);
    s.clearline.clear = IsClear(ReadStringSetting(L"clearlineSettings.textColor", L"default"));

    s.hud.colorPreset = ReadChoiceSetting(L"hudSettings.colorPreset", L"default",
                                          {L"matrix", L"crimson", L"violet"});
    s.hud.frameColor = ReadStringSetting(L"hudSettings.frameColor", L"default");
    s.hud.digitColor = ReadStringSetting(L"hudSettings.digitColor", L"default");
    s.hud.accentColor = ReadStringSetting(L"hudSettings.accentColor", L"default");
    s.hud.secondsColor = ReadStringSetting(L"hudSettings.secondsColor", L"default");
    s.hud.glowColor = ReadStringSetting(L"hudSettings.glowColor", L"default");
    s.hud.showHeaderBar = ReadIntSetting(L"hudSettings.showHeaderBar") != 0;
    s.hud.chassisOpacity = ReadClampedSetting(L"hudSettings.chassisOpacity", 0, 255);

    s.terminal.colorPreset = ReadChoiceSetting(L"terminalSettings.colorPreset", L"amber",
                                               {L"green", L"cyan", L"white"});
    s.terminal.showPromptBar = ReadIntSetting(L"terminalSettings.showPromptBar") != 0;
    s.terminal.showGlow = ReadIntSetting(L"terminalSettings.showGlow") != 0;
    s.terminal.cardOpacity = ReadClampedSetting(L"terminalSettings.cardOpacity", 0, 255);

    Wh_Log(L"Settings loaded: style=%s, fmt=%s, showSec=%d, opacity=%d, font=%d, vertOffset=%d, align=%s, hideWidgets=%d, showBattery=%d",
           s.clockStyle.c_str(), s.timeFormat.c_str(), s.showSeconds, s.glassOpacity,
           s.clockFontSize, s.verticalOffset, s.clockAlignment.c_str(), s.hideDefaultWidgets, s.showBatteryStatus);
}

[[clang::no_destroy]] wuxc::Grid g_lockRootGrid{ nullptr };
[[clang::no_destroy]] wux::UIElement g_activeClockElement{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_hourTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_hourBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_minTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_minBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_secTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_secBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_ampmTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_dateTextBlock{ nullptr };

[[clang::no_destroy]] wuxc::TextBlock g_clearlineTimeText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_clearlineTimeShadow{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_clearlineDateText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_clearlineDateShadow{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_clearlineAmPmShadow{ nullptr };

struct GlassEffectHost {
    wuxc::Grid host{ nullptr };
    wuc::CompositionMaskBrush maskBrush{ nullptr };
    wuc::CompositionEffectBrush edgeBrush{ nullptr };
    wuc::DropShadow dropShadow{ nullptr };
};

struct GlassDigitSlot {
    wuxc::Grid container{ nullptr };
    wuxc::Grid glassHost{ nullptr };
    wuxs::Path mainPath{ nullptr };
    wuxs::Path maskPath{ nullptr };
    GlassEffectHost effectHost;
    wchar_t lastChar = 0;
};

struct DWriteFontContext {
    winrt::com_ptr<IDWriteFontFace> fontFace;
    winrt::com_ptr<ID2D1Factory> d2dFactory;
    double emSize = 100.0;
    double designUnitsPerEm = 2048.0;
    double capHeightDip = 72.0;
    double padX = 12.0;
    double padY = 12.0;
    double slotH = 100.0;
    double baselineY = 84.0;
    double tabularAdvanceDip = 60.0;
    double colonAdvanceDip = 24.0;
    double extraCharSpacingDip = 0.0;
    bool valid = false;
};

[[clang::no_destroy]] std::optional<DWriteFontContext> g_glassDWriteCtx;
[[clang::no_destroy]] std::optional<std::vector<GlassDigitSlot>> g_glassDigitSlots;

[[clang::no_destroy]] std::optional<std::vector<GlassEffectHost>> g_glassEffectHosts;
[[clang::no_destroy]] std::optional<std::vector<GlassDigitSlot>> g_glassVectorSlots;
[[clang::no_destroy]] wuxc::TextBlock g_glassDateText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_glassDateShadow{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_glassAmPmShadow{ nullptr };

[[clang::no_destroy]] wuxc::TextBlock g_stackedHourText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_stackedHourShadow{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_stackedMinText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_stackedMinShadow{ nullptr };
[[clang::no_destroy]] std::optional<DWriteFontContext> g_stackedHourDWrite;
[[clang::no_destroy]] std::optional<DWriteFontContext> g_stackedMinDWrite;
[[clang::no_destroy]] wuxs::Path g_stackedHourPath{ nullptr };
[[clang::no_destroy]] wuxs::Path g_stackedMinPath{ nullptr };
[[clang::no_destroy]] wuxs::Path g_stackedHourMask{ nullptr };
[[clang::no_destroy]] wuxs::Path g_stackedMinMask{ nullptr };
[[clang::no_destroy]] std::optional<GlassEffectHost> g_stackedHourGlass;
[[clang::no_destroy]] std::optional<GlassEffectHost> g_stackedMinGlass;
double g_stackedGlassRowW = 0.0;
int g_stackedGlassAlign = 0;

[[clang::no_destroy]] wuxc::Border g_batteryCapsule{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_batteryIconText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_batteryStatusText{ nullptr };

[[clang::no_destroy]] wux::UIElement g_hudColon1{ nullptr };
[[clang::no_destroy]] wux::UIElement g_hudColon2{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_hudLiveLabel{ nullptr };
[[clang::no_destroy]] std::optional<std::vector<wuxs::Rectangle>> g_hudTicks;
[[clang::no_destroy]] std::optional<std::vector<wuxc::Grid>> g_hudGlowHosts;

[[clang::no_destroy]] wuxc::TextBlock g_terminalArtText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_terminalGlowText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_terminalCursorText{ nullptr };
[[clang::no_destroy]] wuxc::Grid g_terminalGlowHost{ nullptr };
[[clang::no_destroy]] wuxm::SolidColorBrush g_terminalPrimaryBrush{ nullptr };
[[clang::no_destroy]] wuxm::SolidColorBrush g_terminalGlowBrush{ nullptr };

struct TrackedElement {
    wux::FrameworkElement element{ nullptr };
    winrt::Windows::Foundation::IInspectable originalValue{ nullptr };
    bool hadLocalValue = false;
};

[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenClockElements;
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenWidgetElements;

struct TimeCache {
    int lastDisplayHour = -1;
    int lastMinute = -1;
    int lastSecond = -1;
    int lastDay = -1;
    int lastMonth = -1;
    int lastYear = -1;
    std::wstring lastAmPm;
    std::wstring lastDateStr;
    std::wstring lastClearlineTime;
    std::wstring lastClearlineDate;
    std::wstring lastGlassDate;
    std::wstring lastStackedHour;
    std::wstring lastStackedMin;
    std::wstring lastBlockBanner;
    int lastBatteryPct = -1;
    bool lastIsCharging = false;

    void Invalidate() {
        lastDisplayHour = -1;
        lastMinute = -1;
        lastSecond = -1;
        lastDay = -1;
        lastMonth = -1;
        lastYear = -1;
        lastAmPm.clear();
        lastDateStr.clear();
        lastClearlineTime.clear();
        lastClearlineDate.clear();
        lastGlassDate.clear();
        lastStackedHour.clear();
        lastStackedMin.clear();
        lastBlockBanner.clear();
        lastBatteryPct = -1;
        lastIsCharging = false;
    }
} g_timeCache;

struct BatteryInfo {
    bool hasBattery = false;
    bool isCharging = false;
    int percentage = -1;
};

BatteryInfo GetCurrentBatteryInfo() {
    BatteryInfo info;
    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps)) {
        if ((sps.BatteryFlag & 128) == 0 && sps.BatteryLifePercent <= 100) {
            info.hasBattery = true;
            info.percentage = (int)sps.BatteryLifePercent;
            info.isCharging = (sps.BatteryFlag & 8) != 0;
        }
    }
    return info;
}

wux::UIElement CreateBatteryCapsule(bool alignLeft, bool isDarkTheme = false) {
    auto batteryInfo = GetCurrentBatteryInfo();
    if (!batteryInfo.hasBattery) {
        return nullptr;
    }

    wuxc::Border capsule;
    capsule.Name(L"WindhawkBatteryCapsule");
    if (isDarkTheme) {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(210, 14, 14, 14)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
    } else {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, 255, 255, 255)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(55, 255, 255, 255)));
    }
    capsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
    capsule.Padding(wux::Thickness{ 12.0, 4.0, 14.0, 4.0 });
    capsule.Margin(wux::Thickness{ alignLeft ? 6.0 : 0.0, 12.0, 0.0, 0.0 });
    capsule.HorizontalAlignment(alignLeft ? wux::HorizontalAlignment::Left : wux::HorizontalAlignment::Center);

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.VerticalAlignment(wux::VerticalAlignment::Center);

    wuxc::TextBlock iconText;
    iconText.Name(L"WindhawkBatteryIconText");
    iconText.Text(batteryInfo.isCharging ? L"↯ " : L"▮ ");
    iconText.FontSize(12.5);
    iconText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    iconText.Foreground(batteryInfo.isCharging 
        ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10))
        : wuxm::SolidColorBrush(wu::Colors::White()));
    iconText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(iconText);

    wuxc::TextBlock statusText;
    statusText.Name(L"WindhawkBatteryStatusText");
    WCHAR buf[32];
    swprintf_s(buf, L"%d%%", batteryInfo.percentage);
    statusText.Text(buf);
    statusText.FontSize(12.5);
    statusText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    statusText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    statusText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 255, 255, 255)));
    statusText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(statusText);

    capsule.Child(panel);
    capsule.Opacity(g_settings.look.Of(kOther));
    g_batteryCapsule = capsule;
    g_batteryIconText = iconText;
    g_batteryStatusText = statusText;
    return capsule;
}

void ApplyAlignmentAndMargin(wuxc::Grid& rootContainer) {
    if (g_settings.clockAlignment == L"topCenter") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Top);
        rootContainer.Margin(wux::Thickness{ 0.0, 96.0 + (double)g_settings.verticalOffset, 0.0, 0.0 });
    } else if (g_settings.clockAlignment == L"left") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Left);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 80.0, (double)g_settings.verticalOffset, 0.0, 0.0 });
    } else if (g_settings.clockAlignment == L"right") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Right);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 0.0, (double)g_settings.verticalOffset, 80.0, 0.0 });
    } else if (g_settings.clockAlignment == L"bottomLeft") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Left);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Bottom);
        rootContainer.Margin(wux::Thickness{ 80.0, 0.0, 0.0, 80.0 + (double)g_settings.verticalOffset });
    } else {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 0.0, (double)g_settings.verticalOffset, 0.0, 0.0 });
    }
}

static const wchar_t* const ANSI_SHADOW_GLYPHS[11][6] = {
    { L" ██████╗ ",
      L"██╔═████╗",
      L"██║██╔██║",
      L"████╔╝██║",
      L"╚██████╔╝",
      L" ╚═════╝ " },
    { L" ██╗",
      L"███║",
      L"╚██║",
      L" ██║",
      L" ██║",
      L" ╚═╝" },
    { L"██████╗ ",
      L"╚════██╗",
      L" █████╔╝",
      L"██╔═══╝ ",
      L"███████╗",
      L"╚══════╝" },
    { L"██████╗ ",
      L"╚════██╗",
      L" █████╔╝",
      L" ╚═══██╗",
      L"██████╔╝",
      L"╚═════╝ " },
    { L"██╗  ██╗",
      L"██║  ██║",
      L"███████║",
      L"╚════██║",
      L"     ██║",
      L"     ╚═╝" },
    { L"███████╗",
      L"██╔════╝",
      L"███████╗",
      L"╚════██║",
      L"███████║",
      L"╚══════╝" },
    { L" ██████╗ ",
      L"██╔════╝ ",
      L"███████╗ ",
      L"██╔═══██╗",
      L"╚██████╔╝",
      L" ╚═════╝ " },
    { L"███████╗",
      L"╚════██║",
      L"    ██╔╝",
      L"   ██╔╝ ",
      L"   ██║  ",
      L"   ╚═╝  " },
    { L" █████╗ ",
      L"██╔══██╗",
      L"╚█████╔╝",
      L"██╔══██╗",
      L"╚█████╔╝",
      L" ╚════╝ " },
    { L" █████╗ ",
      L"██╔══██╗",
      L"╚██████║",
      L" ╚═══██║",
      L" █████╔╝",
      L" ╚════╝ " },
    { L"   ",
      L"██╗",
      L"╚═╝",
      L"██╗",
      L"╚═╝",
      L"   " }
};

inline std::wstring BuildBlockBanner(const std::wstring& timeStr) {
    std::wstring result;
    result.reserve(320);
    for (int row = 0; row < 6; row++) {
        if (row > 0) result += L"\n";
        bool firstGlyph = true;
        for (wchar_t ch : timeStr) {
            int idx = -1;
            if (ch >= L'0' && ch <= L'9') idx = ch - L'0';
            else if (ch == L':') idx = 10;
            if (idx < 0) continue;
            if (!firstGlyph) result += L"\u00A0";
            for (const wchar_t* p = ANSI_SHADOW_GLYPHS[idx][row]; *p; ++p) {
                result += (*p == L' ') ? L'\u00A0' : *p;
            }
            firstGlyph = false;
        }
    }
    return result;
}

inline void SetBlockBannerRuns(wuxc::TextBlock& tb, const std::wstring& banner,
                              const wuxm::SolidColorBrush& primaryBrush,
                              const wuxm::SolidColorBrush& shadowBrush) {
    auto inlines = tb.Inlines();
    inlines.Clear();
    if (!primaryBrush || !shadowBrush) {
        tb.Text(banner);
        return;
    }

    auto isPrimaryChar = [](wchar_t ch) {
        return ch == L'█' || ch == L' ' || ch == L'\u00A0' || ch == L'\n';
    };

    size_t i = 0;
    const size_t n = banner.size();
    while (i < n) {
        bool primary = isPrimaryChar(banner[i]);
        size_t start = i;
        while (i < n && isPrimaryChar(banner[i]) == primary) {
            i++;
        }
        wuxd::Run run;
        run.Text(banner.substr(start, i - start));
        run.Foreground(primary ? primaryBrush : shadowBrush);
        inlines.Append(run);
    }
}

void UpdateClearlineClock(int displayHour, int minute, int second, bool is12h);
void UpdateGlassClock(int displayHour, int minute, int second, bool is12h);
void UpdateStackedClock(int displayHour, int minute, bool hourChanged, bool minuteChanged);

void UpdateTimeAndDate() {
    SYSTEMTIME st;
    GetLocalTime(&st);

    bool is12h = (g_settings.timeFormat == L"12h");
    int rawHour = st.wHour;
    int displayHour = rawHour;
    bool isPM = (rawHour >= 12);
    const wchar_t* ampmStr = isPM ? L"PM" : L"AM";
    if (is12h) {
        displayHour = rawHour % 12;
        if (displayHour == 0) displayHour = 12;
    }

    bool hourChanged = (displayHour != g_timeCache.lastDisplayHour);
    bool minuteChanged = (st.wMinute != g_timeCache.lastMinute);
    bool secondChanged = (st.wSecond != g_timeCache.lastSecond);
    bool ampmChanged = (g_timeCache.lastAmPm != ampmStr);
    bool dateChanged = (st.wDay != g_timeCache.lastDay || st.wMonth != g_timeCache.lastMonth || st.wYear != g_timeCache.lastYear);

    if (g_ampmTextBlock && ampmChanged) {
        g_ampmTextBlock.Text(ampmStr);
        if (g_clearlineAmPmShadow) {
            g_clearlineAmPmShadow.Text(ampmStr);
        }
        if (g_glassAmPmShadow) {
            g_glassAmPmShadow.Text(ampmStr);
        }
    }
    g_timeCache.lastAmPm = ampmStr;

    if (g_settings.clockStyle == L"clearline") {
        bool shouldUpdateTime = g_settings.showSeconds ? secondChanged : (minuteChanged || hourChanged);
        if (g_glassDigitSlots && (shouldUpdateTime || g_timeCache.lastDisplayHour == -1)) {
            UpdateClearlineClock(displayHour, st.wMinute, st.wSecond, is12h);
        } else if (g_clearlineTimeText && (shouldUpdateTime || g_timeCache.lastClearlineTime.empty())) {
            WCHAR timeBuf[32];
            if (is12h) {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
                }
            } else {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%02d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
                }
            }
            g_clearlineTimeText.Text(timeBuf);
            if (g_clearlineTimeShadow) {
                g_clearlineTimeShadow.Text(timeBuf);
            }
            g_timeCache.lastClearlineTime = timeBuf;
        }

        if (g_clearlineDateText && (dateChanged || g_timeCache.lastClearlineDate.empty())) {
            WCHAR dateBuf[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, d MMMM", dateBuf, ARRAYSIZE(dateBuf)) == 0) {
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf));
            }
            g_clearlineDateText.Text(dateBuf);
            if (g_clearlineDateShadow) {
                g_clearlineDateShadow.Text(dateBuf);
            }
            g_timeCache.lastClearlineDate = dateBuf;
        }
    } else if (IsGlassStyle(g_settings.clockStyle)) {
        bool shouldUpdateTime = g_settings.showSeconds ? secondChanged : (minuteChanged || hourChanged);
        if (shouldUpdateTime || g_timeCache.lastDisplayHour == -1) {
            UpdateGlassClock(displayHour, st.wMinute, st.wSecond, is12h);
        }

        if (g_glassDateText && (dateChanged || g_timeCache.lastGlassDate.empty())) {
            WCHAR dateBuf[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"ddd MMM d", dateBuf, ARRAYSIZE(dateBuf)) == 0) {
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf));
            }
            g_glassDateText.Text(dateBuf);
            if (g_glassDateShadow) {
                g_glassDateShadow.Text(dateBuf);
            }
            g_timeCache.lastGlassDate = dateBuf;
        }
    } else if (IsStackedStyle(g_settings.clockStyle)) {
        UpdateStackedClock(displayHour, st.wMinute, hourChanged, minuteChanged);
    } else if (g_settings.clockStyle == L"blockTerminal") {
        if (g_terminalArtText && (hourChanged || minuteChanged || g_timeCache.lastBlockBanner.empty())) {
            WCHAR timeBuf[16];
            if (is12h) {
                swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
            } else {
                swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
            }
            std::wstring banner = BuildBlockBanner(timeBuf);
            SetBlockBannerRuns(g_terminalArtText, banner, g_terminalPrimaryBrush, g_terminalGlowBrush);
            if (g_terminalGlowText) {
                g_terminalGlowText.Text(banner);
            }
            g_timeCache.lastBlockBanner = banner;
        }

        if (g_secTextBlock && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L":%02d", st.wSecond);
            g_secTextBlock.Text(secBuf);
        }

        if (g_terminalCursorText && secondChanged) {
            g_terminalCursorText.Opacity((st.wSecond % 2 == 0) ? 0.95 : 0.15);
        }
    } else {
        if (g_hourTextBlock && hourChanged) {
            WCHAR hourBuf[8];
            if (is12h) {
                swprintf_s(hourBuf, L"%d", displayHour);
            } else {
                swprintf_s(hourBuf, L"%02d", displayHour);
            }
            g_hourTextBlock.Text(hourBuf);
            if (g_hourBotTextBlock) {
                g_hourBotTextBlock.Text(hourBuf);
            }
        }

        if (g_minTextBlock && minuteChanged) {
            WCHAR minBuf[8];
            swprintf_s(minBuf, L"%02d", st.wMinute);
            g_minTextBlock.Text(minBuf);
            if (g_minBotTextBlock) {
                g_minBotTextBlock.Text(minBuf);
            }
        }

        if (g_secTextBlock && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L"%02d", st.wSecond);
            g_secTextBlock.Text(secBuf);
            if (g_secBotTextBlock) {
                g_secBotTextBlock.Text(secBuf);
            }
        }

        if (g_settings.clockStyle == L"neonHud" && secondChanged) {
            bool pulseState = (st.wSecond % 2 == 0);
            if (g_hudColon1) g_hudColon1.Opacity(pulseState ? 1.0 : 0.3);
            if (g_hudColon2) g_hudColon2.Opacity(pulseState ? 1.0 : 0.3);
            if (g_hudLiveLabel) g_hudLiveLabel.Opacity(pulseState ? 1.0 : 0.55);
            if (g_hudTicks && g_settings.showSeconds) {
                for (size_t i = 0; i < g_hudTicks->size(); ++i) {
                    (*g_hudTicks)[i].Opacity(i <= st.wSecond ? 1.0 : 0.18);
                }
            }
        }
    }

    if (dateChanged) {
        g_timeCache.lastDay = st.wDay;
        g_timeCache.lastMonth = st.wMonth;
        g_timeCache.lastYear = st.wYear;
    }

    if (g_dateTextBlock && g_settings.showDateCapsule && (dateChanged || g_timeCache.lastDateStr.empty())) {
        WCHAR dateBuf[128] = {0};
        bool isStacked = IsStackedStyle(g_settings.clockStyle);
        bool formatted = false;
        if (isStacked) {
            WCHAR rawDate[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, rawDate, ARRAYSIZE(rawDate)) > 0) {
                WCHAR yearStr[16];
                swprintf_s(yearStr, L"%d", st.wYear);
                std::wstring s(rawDate);
                size_t pos = s.find(yearStr);
                if (pos != std::wstring::npos) {
                    size_t eraseStart = pos;
                    size_t eraseCount = wcslen(yearStr);
                    if (eraseStart + eraseCount < s.size() && (s[eraseStart + eraseCount] == L'年' || s[eraseStart + eraseCount] == L'년')) {
                        eraseCount++;
                    }
                    if (eraseStart + eraseCount + 3 <= s.size()) {
                        if (s.substr(eraseStart + eraseCount, 3) == L" г." || s.substr(eraseStart + eraseCount, 3) == L" р.") {
                            eraseCount += 3;
                        }
                    }
                    if (eraseStart >= 2 && s[eraseStart - 2] == L',' && s[eraseStart - 1] == L' ') {
                        eraseStart -= 2;
                        eraseCount += 2;
                    } else if (eraseStart >= 1 && s[eraseStart - 1] == L' ') {
                        eraseStart -= 1;
                        eraseCount += 1;
                    } else if (eraseStart + eraseCount < s.size() && s[eraseStart + eraseCount] == L' ') {
                        eraseCount += 1;
                    }
                    s.erase(eraseStart, eraseCount);
                    while (!s.empty() && (s.front() == L' ' || s.front() == L',')) s.erase(s.begin());
                    while (!s.empty() && (s.back() == L' ' || s.back() == L',')) s.pop_back();
                }
                if (!s.empty()) {
                    wcsncpy_s(dateBuf, s.c_str(), _TRUNCATE);
                    formatted = true;
                }
            }
        }
        if (formatted ||
            GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf)) > 0) {
            g_dateTextBlock.Text(dateBuf);
            g_timeCache.lastDateStr = dateBuf;
        }
    }

    if (g_batteryStatusText && g_settings.showBatteryStatus && (minuteChanged || g_timeCache.lastBatteryPct == -1)) {
        auto bInfo = GetCurrentBatteryInfo();
        if (bInfo.hasBattery) {
            if (bInfo.percentage != g_timeCache.lastBatteryPct || bInfo.isCharging != g_timeCache.lastIsCharging) {
                WCHAR bBuf[32];
                if (g_settings.clockStyle == L"neonHud") {
                    swprintf_s(bBuf, bInfo.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", bInfo.percentage);
                } else {
                    swprintf_s(bBuf, L"%d%%", bInfo.percentage);
                }
                g_batteryStatusText.Text(bBuf);
                if (g_batteryIconText) {
                    g_batteryIconText.Text(bInfo.isCharging ? L"↯ " : L"▮ ");
                    g_batteryIconText.Foreground(bInfo.isCharging 
                        ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10))
                        : wuxm::SolidColorBrush(wu::Colors::White()));
                }
                g_timeCache.lastBatteryPct = bInfo.percentage;
                g_timeCache.lastIsCharging = bInfo.isCharging;
            }
        }
    }

    g_timeCache.lastDisplayHour = displayHour;
    g_timeCache.lastMinute = st.wMinute;
    g_timeCache.lastSecond = st.wSecond;
}


wuxc::TextBlock MakeFlapDigit(double fontSize, wu::Color color, const winrt::hstring& name) {
    wuxc::TextBlock digit;
    digit.Name(name);
    digit.FontSize(fontSize);
    digit.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    digit.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
    digit.Foreground(wuxm::SolidColorBrush(color));
    digit.HorizontalAlignment(wux::HorizontalAlignment::Center);
    digit.VerticalAlignment(wux::VerticalAlignment::Center);
    digit.TextLineBounds(wux::TextLineBounds::Tight);
    digit.Padding(wux::Thickness{0.0, fontSize * 0.04, 0.0, fontSize * 0.04});
    wuxd::Typography::SetNumeralAlignment(digit, wux::FontNumeralAlignment::Tabular);
    return digit;
}

wuxc::Border MakeFlapAmPmTag(PCWSTR name, double fontSize, PCWSTR font, wu::Color background,
                             double radius, wux::Thickness padding, double left, double top) {
    wuxc::TextBlock text;
    text.Name(name);
    text.FontSize(fontSize);
    text.FontFamily(wuxm::FontFamily(font));
    text.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    text.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
    g_ampmTextBlock = text;

    wuxc::Border tag;
    tag.HorizontalAlignment(wux::HorizontalAlignment::Left);
    tag.VerticalAlignment(wux::VerticalAlignment::Top);
    tag.Margin(wux::Thickness{left, top, 0.0, 0.0});
    tag.Background(wuxm::SolidColorBrush(background));
    tag.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(radius));
    tag.Padding(padding);
    tag.Child(text);
    return tag;
}

wuxc::Grid MakeGlassFlapHalf(bool top, double width, double height, double cornerRadius,
                             const wuxc::TextBlock& digit) {
    const bool seam = g_settings.flap.showSplitSeam;
    const double gap = seam ? 4.0 : 0.0;
    const double half = (height - gap) / 2.0;
    const double cut = seam ? 2.0 : 0.0;

    wuxc::Grid layer;
    layer.Width(width);
    layer.Height(height);

    wuxm::RectangleGeometry clip;
    clip.Rect(winrt::Windows::Foundation::Rect{
        0.0f, static_cast<float>(top ? 0.0 : half + gap),
        static_cast<float>(width), static_cast<float>(half)});
    layer.Clip(clip);

    wuxc::Border body;
    body.Opacity(g_settings.look.Of(kCard));
    body.Width(width);
    body.Height(half);
    body.VerticalAlignment(top ? wux::VerticalAlignment::Top : wux::VerticalAlignment::Bottom);
    body.Background(wuxm::SolidColorBrush(
        wu::ColorHelper::FromArgb(static_cast<uint8_t>(g_settings.glassOpacity), 255, 255, 255)));
    body.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 255, 255, 255)));
    body.BorderThickness(top ? wux::Thickness{1.5, 1.5, 1.5, 0.0} : wux::Thickness{1.5, 0.0, 1.5, 1.5});
    body.CornerRadius(top ? wux::CornerRadiusHelper::FromRadii(cornerRadius, cornerRadius, cut, cut)
                          : wux::CornerRadiusHelper::FromRadii(cut, cut, cornerRadius, cornerRadius));
    layer.Children().Append(body);
    layer.Children().Append(digit);
    return layer;
}

wuxc::Grid CreateFlapGlassCard(double width, double height, double cornerRadius, double fontSize,
                               wuxc::TextBlock& outTopText, wuxc::TextBlock& outBotText,
                               const wchar_t* textName, bool isHourCard = false) {
    const wu::Color color = g_settings.flap.hasCustomDigitColor ? g_settings.flap.digitColor
                                                                : wu::Colors::White();
    outTopText = MakeFlapDigit(fontSize, color, textName);
    outBotText = MakeFlapDigit(fontSize, color, winrt::hstring(std::wstring(textName) + L"_Bot"));

    outTopText.Opacity(g_settings.look.Of(kDigits));
    outBotText.Opacity(g_settings.look.Of(kDigits));

    auto topHalf = MakeGlassFlapHalf(true, width, height, cornerRadius, outTopText);
    if (isHourCard && g_settings.timeFormat == L"12h") {
        auto tag = MakeFlapAmPmTag(L"WindhawkFlapGlassAmPmText", 12.0, L"Segoe UI Variable Text",
                                   wu::ColorHelper::FromArgb(45, 255, 255, 255), 6.0,
                                   wux::Thickness{7.0, 2.0, 7.0, 2.0}, 14.0, 12.0);
        tag.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 255, 255, 255)));
        tag.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
        tag.Opacity(g_settings.look.Of(kDate));
        topHalf.Children().Append(tag);
    }

    wuxc::Grid card;
    card.Width(width);
    card.Height(height);
    card.Children().Append(topHalf);
    card.Children().Append(MakeGlassFlapHalf(false, width, height, cornerRadius, outBotText));
    return card;
}

wuxs::Rectangle MakeFlapRect(wu::Color color, double height, wux::HorizontalAlignment horizontal,
                             wux::VerticalAlignment vertical, wux::Thickness margin = {}) {
    wuxs::Rectangle rect;
    rect.Height(height);
    rect.HorizontalAlignment(horizontal);
    rect.VerticalAlignment(vertical);
    rect.Margin(margin);
    rect.Fill(wuxm::SolidColorBrush(color));
    return rect;
}

wuxc::Grid MakeClassicFlapSeam() {
    using H = wux::HorizontalAlignment;
    using V = wux::VerticalAlignment;

    wuxc::Grid seam;
    seam.Height(10.0);
    seam.HorizontalAlignment(H::Stretch);
    seam.VerticalAlignment(V::Center);

    seam.Children().Append(MakeFlapRect(wu::ColorHelper::FromArgb(255, 0, 0, 0), 2.0,
                                        H::Stretch, V::Center, wux::Thickness{4.0, 0.0, 4.0, 0.0}));
    seam.Children().Append(MakeFlapRect(wu::ColorHelper::FromArgb(40, 255, 255, 255), 1.0,
                                        H::Stretch, V::Top, wux::Thickness{4.0, 6.0, 4.0, 0.0}));
    for (H side : {H::Left, H::Right}) {
        auto hinge = MakeFlapRect(wu::ColorHelper::FromArgb(240, 8, 8, 8), 9.0, side, V::Center);
        hinge.Width(4.0);
        hinge.RadiusX(1.0);
        hinge.RadiusY(1.0);
        seam.Children().Append(hinge);
    }
    return seam;
}

wuxc::Grid CreateFlapClassicCard(double width, double height, double cornerRadius, double fontSize,
                                 wuxc::TextBlock& outText, const wchar_t* textName,
                                 bool isHourCard = false) {
    const wu::Color matte = wu::ColorHelper::FromArgb(242, 14, 14, 14);
    const wu::Color color = g_settings.flap.hasCustomDigitColor
        ? g_settings.flap.digitColor
        : wu::ColorHelper::FromArgb(255, 185, 185, 185);

    wuxc::Grid card;
    card.Width(width);
    card.Height(height);

    wuxc::Border body;
    body.Background(wuxm::SolidColorBrush(matte));
    body.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(cornerRadius));
    body.Opacity(g_settings.look.Of(kCard));
    card.Children().Append(body);

    outText = MakeFlapDigit(fontSize, color, textName);
    outText.Opacity(g_settings.look.Of(kDigits));
    card.Children().Append(outText);
    if (g_settings.flap.showSplitSeam) {
        auto seam = MakeClassicFlapSeam();
        seam.Opacity(g_settings.look.Of(kCard));
        card.Children().Append(seam);
    }

    if (isHourCard && g_settings.timeFormat == L"12h") {
        auto tag = MakeFlapAmPmTag(
            L"WindhawkFlapClassicAmPmText", 11.0, L"Consolas",
            wu::ColorHelper::FromArgb(245, 14, 14, 14), 4.0, wux::Thickness{6.0, 1.5, 6.0, 1.5}, 12.0, 10.0);
        tag.Opacity(g_settings.look.Of(kDate));
        card.Children().Append(tag);
    }
    return card;
}

wuxc::Border MakeFlapDatePlate(bool classic) {
    wuxc::TextBlock date;
    date.Name(classic ? L"WindhawkFlapClassicDateText" : L"WindhawkFlapGlassDateText");
    date.FontSize(18.0);
    date.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    date.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    date.Foreground(wuxm::SolidColorBrush(classic ? wu::ColorHelper::FromArgb(240, 185, 185, 185)
                                                  : wu::ColorHelper::FromArgb(240, 255, 255, 255)));
    date.HorizontalAlignment(wux::HorizontalAlignment::Center);
    g_dateTextBlock = date;

    wuxc::Border plate;
    plate.Margin(wux::Thickness{0.0, 18.0, 0.0, 0.0});
    plate.HorizontalAlignment(wux::HorizontalAlignment::Center);
    if (classic) {
        plate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(220, 14, 14, 14)));
        plate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(8.0));
        plate.Padding(wux::Thickness{22.0, 7.0, 22.0, 7.0});
    } else {
        plate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(35, 255, 255, 255)));
        plate.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(60, 255, 255, 255)));
        plate.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
        plate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        plate.Padding(wux::Thickness{20.0, 8.0, 20.0, 8.0});
    }
    plate.Child(date);
    plate.Opacity(g_settings.look.Of(kDate));
    return plate;
}

wux::UIElement BuildFlapClock(bool classic) {
    wuxc::Grid root;
    root.Name(classic ? L"WindhawkFlapClassicClockContainer" : L"WindhawkFlapGlassClockContainer");
    ApplyAlignmentAndMargin(root);

    const double size = g_settings.clockFontSize;
    const double width = size * 2.02;
    const double height = size * 2.05;
    const double digitSize = size * 1.72;
    const double radius = g_settings.flap.cornerRadius >= 0 ? g_settings.flap.cornerRadius
                                                            : classic ? 18.0 : 22.0;

    wuxc::StackPanel cards;
    cards.Orientation(wuxc::Orientation::Horizontal);
    cards.HorizontalAlignment(wux::HorizontalAlignment::Center);
    cards.Spacing(classic ? 20.0 : 22.0);

    struct Face {
        wuxc::TextBlock& top;
        wuxc::TextBlock& bottom;
        PCWSTR glassName;
        PCWSTR classicName;
    };
    const Face faces[] = {
        {g_hourTextBlock, g_hourBotTextBlock, L"WindhawkFlapGlassHourText", L"WindhawkFlapClassicHourText"},
        {g_minTextBlock, g_minBotTextBlock, L"WindhawkFlapGlassMinText", L"WindhawkFlapClassicMinText"},
        {g_secTextBlock, g_secBotTextBlock, L"WindhawkFlapGlassSecText", L"WindhawkFlapClassicSecText"},
    };
    const int count = g_settings.showSeconds ? 3 : 2;
    for (int i = 0; i < count; ++i) {
        const Face& face = faces[i];
        cards.Children().Append(
            classic ? CreateFlapClassicCard(width, height, radius, digitSize, face.top,
                                            face.classicName, i == 0)
                    : CreateFlapGlassCard(width, height, radius, digitSize, face.top, face.bottom,
                                          face.glassName, i == 0));
    }

    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Vertical);
    content.HorizontalAlignment(wux::HorizontalAlignment::Center);
    content.Children().Append(cards);
    if (g_settings.showDateCapsule) content.Children().Append(MakeFlapDatePlate(classic));
    if (g_settings.showBatteryStatus) {
        if (auto battery = CreateBatteryCapsule(false, classic)) content.Children().Append(battery);
    }

    root.Children().Append(content);
    UpdateTimeAndDate();
    return root;
}

wux::UIElement BuildFlapGlassClock() { return BuildFlapClock(false); }
wux::UIElement BuildFlapClassicClock() { return BuildFlapClock(true); }

wux::UIElement Fade(const wux::UIElement& element, const Look& look, LookPart part) {
    if (look.v[part] >= 100) return element;
    wuxc::Grid layer;
    layer.Opacity(look.Of(part));
    layer.Children().Append(element);
    return layer;
}


struct ArtState {
    wuxc::TextBlock hour{nullptr}, min{nullptr}, sec{nullptr}, ampm{nullptr}, date{nullptr},
        battery{nullptr}, live{nullptr};
    wux::UIElement colon1{nullptr}, colon2{nullptr};
    std::vector<wuxs::Rectangle> ticks;
    std::vector<wuxc::Grid> glowHosts;
    std::vector<GlassDigitSlot> slots;
    std::optional<DWriteFontContext> font;
    wuxc::TextBlock banner{nullptr};
    std::wstring shownBanner;
    std::shared_ptr<void> retro;
    std::shared_ptr<void> lyrics;
    std::wstring custom;
    wuxc::Border vizSlot{nullptr};
    wuxc::StackPanel vizHost{nullptr};
    std::wstring vizLook;
    std::shared_ptr<void> react;
    std::chrono::steady_clock::time_point animSince{};
};

wuxc::TextBlock MakeHudText(PCWSTR text, double size, wu::Color color, PCWSTR font = L"Consolas") {
    wuxc::TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.FontFamily(wuxm::FontFamily(font));
    block.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    block.Foreground(wuxm::SolidColorBrush(color));
    block.VerticalAlignment(wux::VerticalAlignment::Center);
    return block;
}

wuxm::PointCollection MakeHudPoints(std::initializer_list<winrt::Windows::Foundation::Point> list) {
    wuxm::PointCollection points;
    for (auto point : list) points.Append(point);
    return points;
}

bool AttachHudGlow(const wuxc::Grid& host, const wuxc::TextBlock& text, wu::Color color) {
    try {
        auto compositor = wuxh::ElementCompositionPreview::GetElementVisual(host).Compositor();
        auto shadow = compositor.CreateDropShadow();
        shadow.Color(color);
        shadow.BlurRadius(24.0f);
        shadow.Opacity(0.95f);
        shadow.Mask(text.GetAlphaMask());

        auto visual = compositor.CreateSpriteVisual();
        visual.RelativeSizeAdjustment(winrt::Windows::Foundation::Numerics::float2{1.0f, 1.0f});
        visual.Shadow(shadow);
        wuxh::ElementCompositionPreview::SetElementChildVisual(host, visual);
        return true;
    } catch (...) {
        Wh_Log(L"Failed to attach Neon HUD glow");
    }
    return false;
}

wuxc::Grid MakeHudDigits(double fontSize, wu::Color color, wu::Color glow, PCWSTR name,
                         ArtState& refs, wuxc::TextBlock& out, const Look& look) {
    wuxc::Grid cell;
    cell.Width(fontSize * 1.22);

    wuxc::Grid glowHost;
    glowHost.Opacity(look.Of(kGlow));
    cell.Children().Append(glowHost);

    auto text = MakeHudText(L"00", fontSize, color, L"Bahnschrift, Segoe UI Variable Display");
    text.Name(name);
    text.Width(fontSize * 1.22);
    text.TextAlignment(wux::TextAlignment::Center);
    text.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
    text.LineHeight(fontSize * 1.2);
    wuxd::Typography::SetNumeralAlignment(text, wux::FontNumeralAlignment::Tabular);
    cell.Children().Append(Fade(text, look, kDigits));

    if (AttachHudGlow(glowHost, text, glow)) refs.glowHosts.push_back(glowHost);
    out = text;
    return cell;
}

wuxc::StackPanel MakeHudColon(double fontSize, wu::Color color) {
    wuxc::StackPanel colon;
    colon.Orientation(wuxc::Orientation::Vertical);
    colon.Width(fontSize * 0.24);
    colon.VerticalAlignment(wux::VerticalAlignment::Center);
    const double side = fontSize * 0.085;
    for (int i = 0; i < 2; ++i) {
        wuxs::Polygon diamond;
        const float d = (float)side;
        diamond.Points(MakeHudPoints({{d / 2, 0}, {d, d / 2}, {d / 2, d}, {0, d / 2}}));
        diamond.Fill(wuxm::SolidColorBrush(color));
        diamond.HorizontalAlignment(wux::HorizontalAlignment::Center);
        diamond.Margin(wux::Thickness{0.0, side * 0.8, 0.0, side * 0.8});
        colon.Children().Append(diamond);
    }
    return colon;
}

wuxc::Grid BuildHudFrame(int clockSize, bool seconds, bool is12h, ArtState& refs,
                         const Look& look, const std::optional<wu::Color>& tint = std::nullopt) {
    wu::Color primary = wu::ColorHelper::FromArgb(255, 165, 22, 36);
    wu::Color accent = wu::ColorHelper::FromArgb(255, 240, 228, 200);
    wu::Color hot = wu::ColorHelper::FromArgb(255, 214, 40, 52);
    wu::Color digits = wu::ColorHelper::FromArgb(255, 255, 248, 231);
    wu::Color glow = wu::ColorHelper::FromArgb(255, 255, 52, 44);
    wu::Color label = accent;
    wu::Color base = wu::ColorHelper::FromArgb(255, 20, 6, 8);
    if (g_settings.hud.colorPreset == L"matrix") {
        primary = wu::ColorHelper::FromArgb(255, 0, 255, 136);
        accent = wu::ColorHelper::FromArgb(255, 180, 255, 120);
        hot = wu::ColorHelper::FromArgb(255, 0, 210, 106);
        digits = wu::ColorHelper::FromArgb(255, 220, 255, 235);
    } else if (g_settings.hud.colorPreset == L"crimson") {
        primary = wu::ColorHelper::FromArgb(255, 255, 45, 85);
        accent = wu::ColorHelper::FromArgb(255, 255, 176, 0);
        hot = wu::ColorHelper::FromArgb(255, 255, 120, 0);
        digits = wu::ColorHelper::FromArgb(255, 255, 235, 235);
    } else if (g_settings.hud.colorPreset == L"violet") {
        primary = wu::ColorHelper::FromArgb(255, 191, 90, 242);
        accent = wu::ColorHelper::FromArgb(255, 0, 245, 255);
        hot = wu::ColorHelper::FromArgb(255, 255, 80, 200);
        digits = wu::ColorHelper::FromArgb(255, 242, 235, 255);
    }
    if (g_settings.hud.colorPreset == L"matrix" || g_settings.hud.colorPreset == L"crimson" ||
        g_settings.hud.colorPreset == L"violet") {
        glow = label = primary;
        base = wu::ColorHelper::FromArgb(255, 8, 10, 18);
    }
    ResolveColorSetting(g_settings.hud.frameColor, primary);
    ResolveColorSetting(g_settings.hud.digitColor, digits);
    if (ResolveColorSetting(g_settings.hud.accentColor, accent)) label = accent;
    ResolveColorSetting(g_settings.hud.secondsColor, hot);
    ResolveColorSetting(g_settings.hud.glowColor, glow);
    auto alpha = [](wu::Color c, uint8_t a) { return wu::ColorHelper::FromArgb(a, c.R, c.G, c.B); };
    const wu::Color digitText = tint.value_or(digits);
    const wu::Color digitGlow = tint.value_or(glow);
    const wu::Color secText = tint.value_or(hot);

    const double fontSize = clockSize * 0.9;
    const double k = std::max(0.65, clockSize / 165.0);
    const bool header = g_settings.hud.showHeaderBar;
    const bool footer = g_settings.showDateCapsule || is12h ||
                        (!header && g_settings.showBatteryStatus);

    const double digitsW = fontSize * 1.22 * (seconds ? 3 : 2) +
                           fontSize * 0.24 * (seconds ? 2 : 1);
    const double padX = 40.0 * k, padY = 20.0 * k;
    const double width = std::max(digitsW, 440.0 * k) + 2 * padX;
    const double inner = width - 2 * padX;
    const double headerH = header ? 36.0 * k : 0.0;
    const double digitsH = fontSize * 1.2;
    const double meterH = 14.0 * k;
    const double footerH = footer ? 44.0 * k : 0.0;
    const double height = 2 * padY + headerH + digitsH + meterH + footerH;
    const double cut = 24.0 * k;

    wuxc::Grid frame;
    frame.Width(width);
    frame.Height(height);

    auto chassis = [&](double thickness, wu::Color stroke, wu::Color fill) {
        wuxs::Polygon shape;
        const float w = (float)width, h = (float)height, c = (float)cut;
        shape.Points(MakeHudPoints({{c, 0}, {w, 0}, {w, h - c}, {w - c, h}, {0, h}, {0, c}}));
        shape.Fill(wuxm::SolidColorBrush(fill));
        shape.Stroke(wuxm::SolidColorBrush(stroke));
        shape.StrokeThickness(thickness);
        shape.Opacity(look.Of(kCard));
        frame.Children().Append(shape);
    };
    chassis(7.0, alpha(primary, 40),
            alpha(base, (uint8_t)g_settings.hud.chassisOpacity));
    chassis(1.5, alpha(primary, 190), wu::ColorHelper::FromArgb(0, 0, 0, 0));

    auto accentLine = [&](wu::Color color, const wuxm::PointCollection& points) {
        wuxs::Polyline line;
        line.Points(points);
        line.Stroke(wuxm::SolidColorBrush(color));
        line.StrokeThickness(3.5);
        line.Opacity(look.Of(kCard));
        frame.Children().Append(line);
    };
    {
        const float w = (float)width, h = (float)height, c = (float)cut, len = (float)(34.0 * k);
        accentLine(accent, MakeHudPoints({{0, c + len}, {0, c}, {c, 0}, {c + len, 0}}));
        accentLine(hot, MakeHudPoints({{w, h - c - len}, {w, h - c}, {w - c, h}, {w - c - len, h}}));
    }

    wuxc::StackPanel content;
    content.Width(inner);
    content.HorizontalAlignment(wux::HorizontalAlignment::Center);
    content.VerticalAlignment(wux::VerticalAlignment::Center);

    wuxc::TextBlock battery{nullptr};
    if (g_settings.showBatteryStatus) {
        auto info = GetCurrentBatteryInfo();
        if (info.hasBattery) {
            battery = MakeHudText(L"", 13.0 * k, accent);
            battery.Name(L"WindhawkHudBatteryText");
            battery.Opacity(look.Of(kOther));
            refs.battery = battery;
        }
    }

    if (header) {
        wuxc::Grid top;
        top.Height(headerH);

        auto tag = MakeHudText(L"\x25C6 SYS.LOC // TIME_SYNC", 12.0 * k, alpha(label, 220));
        tag.CharacterSpacing(120);
        tag.VerticalAlignment(wux::VerticalAlignment::Top);
        tag.Opacity(look.Of(kOther));
        top.Children().Append(tag);

        wuxc::StackPanel status;
        status.Orientation(wuxc::Orientation::Horizontal);
        status.HorizontalAlignment(wux::HorizontalAlignment::Right);
        status.VerticalAlignment(wux::VerticalAlignment::Top);
        status.Spacing(14.0 * k);
        auto live = MakeHudText(L"\x25CF ONLINE", 12.0 * k, hot);
        status.Children().Append(Fade(live, look, kOther));
        refs.live = live;
        if (battery) status.Children().Append(battery);
        top.Children().Append(status);

        wuxs::Rectangle rule;
        rule.Height(1.0);
        rule.Fill(wuxm::SolidColorBrush(alpha(primary, 60)));
        rule.VerticalAlignment(wux::VerticalAlignment::Bottom);
        rule.Margin(wux::Thickness{0.0, 0.0, 0.0, 8.0 * k});
        rule.Opacity(look.Of(kCard));
        top.Children().Append(rule);
        content.Children().Append(top);
    }

    wuxc::StackPanel time;
    time.Orientation(wuxc::Orientation::Horizontal);
    time.HorizontalAlignment(wux::HorizontalAlignment::Center);
    time.Height(digitsH);

    time.Children().Append(MakeHudDigits(fontSize, digitText, digitGlow, L"WindhawkHudHourText", refs, refs.hour, look));
    auto colon1 = MakeHudColon(fontSize, accent);
    time.Children().Append(Fade(colon1, look, kDigits));
    refs.colon1 = colon1;
    time.Children().Append(MakeHudDigits(fontSize, digitText, digitGlow, L"WindhawkHudMinText", refs, refs.min, look));
    if (seconds) {
        auto colon2 = MakeHudColon(fontSize, hot);
        time.Children().Append(Fade(colon2, look, kDigits));
        refs.colon2 = colon2;
        time.Children().Append(MakeHudDigits(fontSize, secText, secText, L"WindhawkHudSecText", refs, refs.sec, look));
    }
    content.Children().Append(time);

    wuxc::StackPanel meter;
    meter.Orientation(wuxc::Orientation::Horizontal);
    meter.Height(meterH);
    meter.Opacity(look.Of(kOther));
    const double step = inner / 60.0;
    for (int i = 0; i < 60; ++i) {
        wuxs::Rectangle tick;
        tick.Width(step * 0.6);
        tick.Height(i % 15 == 0 ? meterH : meterH * 0.6);
        tick.Margin(wux::Thickness{step * 0.2, 0.0, step * 0.2, 0.0});
        tick.VerticalAlignment(wux::VerticalAlignment::Bottom);
        tick.Fill(wuxm::SolidColorBrush(i % 15 == 0 ? accent : primary));
        tick.Opacity(seconds ? 0.18 : 0.55);
        meter.Children().Append(tick);
        refs.ticks.push_back(tick);
    }
    content.Children().Append(meter);

    if (footer) {
        wuxc::StackPanel bottom;
        bottom.Orientation(wuxc::Orientation::Horizontal);
        bottom.HorizontalAlignment(wux::HorizontalAlignment::Center);
        bottom.Height(footerH);
        bottom.Padding(wux::Thickness{0.0, 10.0 * k, 0.0, 0.0});
        bottom.Spacing(14.0 * k);

        if (g_settings.showDateCapsule) {
            auto date = MakeHudText(L"", 19.0 * k, label, L"Bahnschrift, Segoe UI Variable Display");
            date.Name(L"WindhawkHudDateText");
            date.CharacterSpacing(80);
            date.MaxWidth(inner * 0.75);
            date.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            date.Opacity(look.Of(kDate));
            bottom.Children().Append(date);
            refs.date = date;
        }
        if (is12h) {
            auto ampm = MakeHudText(L"", 19.0 * k, accent, L"Bahnschrift, Segoe UI Variable Display");
            ampm.Name(L"WindhawkHudAmPmText");
            ampm.Opacity(look.Of(kDate));
            bottom.Children().Append(ampm);
            refs.ampm = ampm;
        }
        if (!header && battery) bottom.Children().Append(battery);
        content.Children().Append(bottom);
    }

    frame.Children().Append(content);
    return frame;
}

wux::UIElement BuildHudClock() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkHudContainer");
    ApplyAlignmentAndMargin(rootContainer);

    ArtState refs;
    rootContainer.Children().Append(BuildHudFrame(g_settings.clockFontSize, g_settings.showSeconds,
                                                  g_settings.timeFormat == L"12h", refs, g_settings.look));
    g_hourTextBlock = refs.hour;
    g_minTextBlock = refs.min;
    g_secTextBlock = refs.sec;
    g_ampmTextBlock = refs.ampm;
    g_dateTextBlock = refs.date;
    g_batteryStatusText = refs.battery;
    g_hudLiveLabel = refs.live;
    g_hudColon1 = refs.colon1;
    g_hudColon2 = refs.colon2;
    g_hudTicks = std::move(refs.ticks);
    g_hudGlowHosts = std::move(refs.glowHosts);
    UpdateTimeAndDate();
    return rootContainer;
}

void ShowHudArt(const wuxc::StackPanel& panel, std::shared_ptr<ArtState>& refs,
                const std::wstring& time, double px, const std::optional<wu::Color>& tint,
                const Look& look) {
    const size_t first = time.find(L':'), last = time.rfind(L':');
    if (first == std::wstring::npos) return;
    const bool seconds = first != last;

    if (!refs || panel.Children().Size() == 0) {
        refs = std::make_shared<ArtState>();
        panel.Children().Clear();
        panel.Children().Append(BuildHudFrame(std::max(20, (int)px), seconds, false, *refs, look, tint));
    }

    SYSTEMTIME st;
    GetLocalTime(&st);
    refs->hour.Text(time.substr(0, first));
    refs->min.Text(time.substr(first + 1, 2));
    if (refs->sec && seconds) refs->sec.Text(time.substr(last + 1));

    const bool even = st.wSecond % 2 == 0;
    if (seconds) {
        if (refs->colon1) refs->colon1.Opacity(even ? 1.0 : 0.3);
        if (refs->colon2) refs->colon2.Opacity(even ? 1.0 : 0.3);
        for (size_t i = 0; i < refs->ticks.size(); ++i) {
            refs->ticks[i].Opacity(i <= st.wSecond ? 1.0 : 0.18);
        }
    }
    if (refs->date) {
        WCHAR date[128];
        if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, date, ARRAYSIZE(date))) {
            refs->date.Text(date);
        }
    }
    if (refs->battery) {
        auto info = GetCurrentBatteryInfo();
        WCHAR text[32];
        swprintf_s(text, info.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", info.percentage);
        refs->battery.Text(text);
    }
}



struct GlassGaussianBlurEffect : winrt::implements<
    GlassGaussianBlurEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassBlur" };
    float m_blurAmount = 8.0f;
    wge::IGraphicsEffectSource m_source{ nullptr };

    GlassGaussianBlurEffect(float blurAmount, wge::IGraphicsEffectSource const& source)
        : m_blurAmount(blurAmount), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1GaussianBlur;
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"BlurAmount") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 3;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            winrt::Windows::Foundation::IInspectable pv{ nullptr };
            if (index == D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateSingle(m_blurAmount);
            } else if (index == D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u);
            } else if (index == D2D1_GAUSSIANBLUR_PROP_BORDER_MODE) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateUInt32((uint32_t)D2D1_BORDER_MODE_HARD);
            } else {
                return E_INVALIDARG;
            }
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

struct GlassSaturationEffect : winrt::implements<
    GlassSaturationEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassSat" };
    float m_saturation = 1.25f;
    wge::IGraphicsEffectSource m_source{ nullptr };

    float m_lift;

    GlassSaturationEffect(float saturation, wge::IGraphicsEffectSource const& source, float lift)
        : m_saturation(saturation), m_source(source), m_lift(lift) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1ColorMatrix;
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR, UINT*, GRAPHICS_EFFECT_PROPERTY_MAPPING*) noexcept override {
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 3;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            using winrt::Windows::Foundation::PropertyValue;
            winrt::Windows::Foundation::IInspectable pv{ nullptr };
            if (index == 0) {
                const float k = m_saturation;
                const float r = 0.2126f * (1 - k), g = 0.7152f * (1 - k), b = 0.0722f * (1 - k);
                const std::array<float, 20> matrix{r + k, r,     r,     0,
                                                   g,     g + k, g,     0,
                                                   b,     b,     b + k, 0,
                                                   0,     0,     0,     1,
                                                   m_lift, m_lift, m_lift, 0};
                pv = PropertyValue::CreateSingleArray(matrix);
            } else if (index == 1) {
                pv = PropertyValue::CreateUInt32(1u);
            } else if (index == 2) {
                pv = PropertyValue::CreateBoolean(true);
            } else {
                return E_INVALIDARG;
            }
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

struct GlassCompositeEffect : winrt::implements<
    GlassCompositeEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassComposite" };
    uint32_t m_mode;
    wge::IGraphicsEffectSource m_sources[2];

    GlassCompositeEffect(D2D1_COMPOSITE_MODE mode, wge::IGraphicsEffectSource const& destination,
                         wge::IGraphicsEffectSource const& source)
        : m_mode((uint32_t)mode), m_sources{destination, source} {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1Composite;
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR, UINT*, GRAPHICS_EFFECT_PROPERTY_MAPPING*) noexcept override {
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index != 0) return E_INVALIDARG;
        try {
            auto pv = winrt::Windows::Foundation::PropertyValue::CreateUInt32(m_mode);
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index >= 2) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_sources[index];
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 2;
        return S_OK;
    }
};

struct GlassLensEffect : winrt::implements<
    GlassLensEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassLens" };
    std::array<float, 6> m_matrix;
    wge::IGraphicsEffectSource m_source{ nullptr };

    GlassLensEffect(float scale, float centerX, float centerY, wge::IGraphicsEffectSource const& source)
        : m_matrix{scale, 0.0f, 0.0f, scale, centerX * (1.0f - scale), centerY * (1.0f - scale)},
          m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = {0x6aa97485, 0x6354, 0x4cfc, {0x90, 0x8c, 0xe4, 0xa7, 0x4f, 0x62, 0xc9, 0x6c}};
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR, UINT*, GRAPHICS_EFFECT_PROPERTY_MAPPING*) noexcept override {
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 4;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            using winrt::Windows::Foundation::PropertyValue;
            winrt::Windows::Foundation::IInspectable pv{ nullptr };
            if (index == 0) pv = PropertyValue::CreateUInt32(1u);
            else if (index == 1) pv = PropertyValue::CreateUInt32(1u);
            else if (index == 2) pv = PropertyValue::CreateSingleArray(m_matrix);
            else if (index == 3) pv = PropertyValue::CreateSingle(0.0f);
            else return E_INVALIDARG;
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

inline int GetEffectiveLiquidGlass(const std::wstring& style) {
    if (g_settings.clearline.liquidGlass >= 0) {
        return g_settings.clearline.liquidGlass;
    }
    return (style == L"clearline") ? 165 : 170;
}

inline uint8_t LerpByte(int a, int b, double t) {
    int v = (int)std::lround((double)a + ((double)b - (double)a) * t);
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (uint8_t)v;
}

wuxm::Brush CreateLiquidGlassFillBrush(wu::Color baseColor, int glassLevel) {
    if (glassLevel <= 0) {
        return wuxm::SolidColorBrush(baseColor);
    }

    double t = std::min(glassLevel, 100) / 100.0;
    const double extra = std::max(0, glassLevel - 100) / 100.0;
    uint8_t a0 = LerpByte(baseColor.A, 150, t);
    uint8_t a1 = LerpByte(baseColor.A, 34, t);
    uint8_t a2 = LerpByte(baseColor.A, 44, t);
    uint8_t a3 = LerpByte(baseColor.A, 120, t);
    if (extra > 0) {
        a0 = LerpByte(a0, 185, extra);
        a1 = LerpByte(a1, 115, extra);
        a2 = LerpByte(a2, 100, extra);
        a3 = LerpByte(a3, 155, extra);
    }

    uint8_t rHi = LerpByte(baseColor.R, 255, 0.45 * t);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.45 * t);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.45 * t);

    wuxm::LinearGradientBrush grad;
    grad.StartPoint({ 0.0f, 0.0f });
    grad.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(a0, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.28);
    s1.Color(wu::ColorHelper::FromArgb(a1, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(0.72);
    s2.Color(wu::ColorHelper::FromArgb(a2, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s3;
    s3.Offset(1.0);
    s3.Color(wu::ColorHelper::FromArgb(a3, rHi, gHi, bHi));

    grad.GradientStops().Append(s0);
    grad.GradientStops().Append(s1);
    grad.GradientStops().Append(s2);
    grad.GradientStops().Append(s3);
    return grad;
}

wuxm::Brush CreateLiquidGlassRimBrush(wu::Color baseColor, int glassLevel) {
    double t = (double)glassLevel / 100.0;
    uint8_t rHi = LerpByte(baseColor.R, 255, 0.80);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.80);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.80);

    uint8_t aTop = (uint8_t)std::clamp((int)std::lround(155.0 + 100.0 * t), 0, 255);
    uint8_t aMid = (uint8_t)std::clamp((int)std::lround(55.0 + 40.0 * t), 0, 125);
    uint8_t aBot = (uint8_t)std::clamp((int)std::lround(115.0 + 105.0 * t), 0, 225);
    if (glassLevel > 100) {
        const double u = std::min(glassLevel - 100, 100) / 100.0;
        aTop = LerpByte(aTop, 190, u);
        aMid = LerpByte(aMid, 45, u);
        aBot = LerpByte(aBot, 125, u);
    }

    wuxm::LinearGradientBrush rim;
    rim.StartPoint({ 0.0f, 0.0f });
    rim.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(aTop, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.46);
    s1.Color(wu::ColorHelper::FromArgb(aMid, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(1.0);
    s2.Color(wu::ColorHelper::FromArgb(aBot, rHi, gHi, bHi));

    rim.GradientStops().Append(s0);
    rim.GradientStops().Append(s1);
    rim.GradientStops().Append(s2);
    return rim;
}

Look ResolveLook(const LookValues& own) {
    Look look = g_settings.look;
    for (int i = 0; i < kLookCount; i++) {
        if (own[i] >= 0) look.v[i] = own[i];
    }
    return look;
}

int ClearLevel(int glassLevel, bool clear) { return clear && glassLevel <= 0 ? 170 : glassLevel; }

void StyleGlassFace(const wuxs::Path& face, wu::Color color, int glassLevel, double rim, bool stroked,
                    const Look& look) {
    auto fill = CreateLiquidGlassFillBrush(color, glassLevel);
    fill.Opacity(look.clear ? 0.0 : look.Of(kTint));
    face.Fill(fill);
    if (!stroked) return;
    auto stroke = CreateLiquidGlassRimBrush(look.clear ? wu::Colors::White() : color,
                                            look.clear ? 100 : glassLevel);
    stroke.Opacity(look.Of(kBorder));
    face.Stroke(stroke);
    face.StrokeThickness(look.v[kThickness] > 0 ? look.v[kThickness] / 10.0 : look.clear ? 0.75 : rim);
    face.StrokeLineJoin(wuxm::PenLineJoin::Round);
}

template <typename MakeData>
wuxs::Path AddGlassMask(const wuxc::Grid& parent, const wuxs::Path& face, wu::Color color, int glassLevel,
                        double rim, bool stroked, const Look& look, MakeData&& makeData) {
    if (!look.clear && look.v[kTint] >= 100 && look.v[kBorder] >= 100) return face;
    wuxs::Path mask;
    mask.Width(face.Width());
    mask.Height(face.Height());
    if (look.clear) {
        mask.Fill(wuxm::SolidColorBrush(wu::Colors::White()));
    } else {
        Look base;
        base.v[kThickness] = look.v[kThickness];
        StyleGlassFace(mask, color, glassLevel, rim, stroked, base);
    }
    if (auto data = makeData()) mask.Data(data);
    wuxc::Grid layer;
    layer.Opacity(0.004);
    layer.IsHitTestVisible(false);
    layer.Children().Append(mask);
    parent.Children().Append(layer);
    return mask;
}

wuc::CompositionBrush CreateBlurredBackdropBrush(wuc::Compositor const& compositor, int glassLevel) {
    float t = (float)glassLevel / 100.0f;
    float blurRadius = 3.5f + 13.5f * std::min(t, 1.0f);
    const float extra = std::max(0.0f, t - 1.0f);
    blurRadius += 5.0f * extra;
    float saturation = 1.12f + 0.30f * t;

    try {
        wuc::CompositionEffectSourceParameter sourceParam(L"Backdrop");
        auto blurEffect = winrt::make<GlassGaussianBlurEffect>(blurRadius, sourceParam);
        auto satEffect = winrt::make<GlassSaturationEffect>(saturation, blurEffect, 0.10f * extra);
        auto factory = compositor.CreateEffectFactory(satEffect);
        if (factory) {
            auto effectBrush = factory.CreateBrush();
            if (effectBrush) {
                effectBrush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                return effectBrush;
            }
        }
    } catch (...) {
        Wh_Log(L"Liquid Glass D2D1 effect graph unavailable; falling back to raw backdrop.");
    }

    try {
        return compositor.CreateBackdropBrush();
    } catch (...) {
        return nullptr;
    }
}

wuc::CompositionEffectBrush CreateLiquidEdgeBrush(wuc::Compositor const& compositor,
                                                  wuc::CompositionBrush const& alphaMask, int glassLevel,
                                                  bool clear, float width, float height) {
    try {
        const float t = std::min(glassLevel, 200) / 200.0f;
        const float band = std::clamp(height * (0.012f + 0.022f * t) * (clear ? 2.0f : 1.0f), 2.0f, clear ? 36.0f : 22.0f);
        wuc::CompositionEffectSourceParameter backdrop(L"Backdrop"), mask(L"Mask");

        auto soft = winrt::make<GlassGaussianBlurEffect>(band, mask);
        auto edge = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_DESTINATION_OUT, mask, soft);
        auto strong = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_OVER, edge, edge);
        auto rim = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_OVER, strong, strong);

        auto lens = winrt::make<GlassLensEffect>(clear ? 1.35f + 0.55f * t : 1.10f + 0.30f * t, width / 2, height / 2, backdrop);
        auto vivid = winrt::make<GlassSaturationEffect>(clear ? 1.0f : 1.2f + 0.4f * t, lens,
                                                        clear ? 0.0f : 0.14f * t);
        auto bent = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_IN, rim, vivid);

        auto zoom = winrt::make<GlassLensEffect>(1.18f, width / 2, height / 2, backdrop);
        auto middle = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_IN, mask, zoom);
        auto wide = winrt::make<GlassGaussianBlurEffect>(band * 2.2f, mask);
        auto ring = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_DESTINATION_OUT, mask, wide);
        auto ringFull = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_OVER, ring, ring);
        auto halfLens = winrt::make<GlassLensEffect>(1.45f, width / 2, height / 2, backdrop);
        auto halfBent = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_IN, ringFull, halfLens);
        auto curve = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_OVER, middle, halfBent);
        auto lensed = winrt::make<GlassCompositeEffect>(D2D1_COMPOSITE_MODE_SOURCE_OVER, curve, bent);
        auto factory = clear ? compositor.CreateEffectFactory(lensed) : compositor.CreateEffectFactory(bent);

        auto brush = factory.CreateBrush();
        brush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
        brush.SetSourceParameter(L"Mask", alphaMask);
        return brush;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Liquid edge refraction unavailable: %s", e.message().c_str());
    }
    return nullptr;
}

GlassEffectHost AttachLiquidGlassBackdrop(
    wuxc::Grid& hostGrid,
    wuc::CompositionBrush const& alphaMask,
    int glassLevel,
    const Look& look,
    bool showShadow,
    float shadowBlur = 18.0f,
    float shadowOffsetY = 4.0f,
    bool track = true)
{
    GlassEffectHost result;
    showShadow = showShadow && !look.clear && look.v[kShadow] > 0;
    if (!hostGrid || !alphaMask || (glassLevel <= 0 && !showShadow)) {
        return result;
    }

    try {
        auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(hostGrid);
        auto compositor = hostVisual.Compositor();
        auto container = compositor.CreateContainerVisual();
        container.RelativeSizeAdjustment({ 1.0f, 1.0f });

        if (showShadow) {
            auto dropShadow = compositor.CreateDropShadow();
            dropShadow.Color(wu::ColorHelper::FromArgb(165, 0, 0, 0));
            dropShadow.BlurRadius(shadowBlur);
            dropShadow.Opacity(0.85f * static_cast<float>(look.Of(kShadow)));
            dropShadow.Offset({ 0.0f, shadowOffsetY, 0.0f });
            dropShadow.Mask(alphaMask);

            auto shadowVisual = compositor.CreateSpriteVisual();
            shadowVisual.RelativeSizeAdjustment({ 1.0f, 1.0f });
            shadowVisual.Shadow(dropShadow);
            container.Children().InsertAtBottom(shadowVisual);
            result.dropShadow = dropShadow;
        }

        if (glassLevel > 0) {
            float t = (float)glassLevel / 100.0f;
            const double w = hostGrid.Width(), h = hostGrid.Height();
            auto backdrop = look.clear || look.v[kFrost] <= 0
                                ? wuc::CompositionBrush{nullptr}
                                : CreateBlurredBackdropBrush(compositor, glassLevel);
            if (backdrop) {
                auto maskBrush = compositor.CreateMaskBrush();
                maskBrush.Source(backdrop);
                maskBrush.Mask(alphaMask);

                auto glassVisual = compositor.CreateSpriteVisual();
                glassVisual.RelativeSizeAdjustment({ 1.0f, 1.0f });
                glassVisual.Opacity(std::min(1.0f, 0.70f + 0.30f * t) * static_cast<float>(look.Of(kFrost)));
                glassVisual.Brush(maskBrush);
                container.Children().InsertAtTop(glassVisual);
                result.maskBrush = maskBrush;
            }

            if (look.v[kEdge] > 0 && !std::isnan(w) && !std::isnan(h)) {
                if (auto edge = CreateLiquidEdgeBrush(compositor, alphaMask, glassLevel, look.clear, (float)w,
                                                      (float)h)) {
                    auto edgeVisual = compositor.CreateSpriteVisual();
                    edgeVisual.RelativeSizeAdjustment({ 1.0f, 1.0f });
                    edgeVisual.Brush(edge);
                    edgeVisual.Opacity(static_cast<float>(look.Of(kEdge)));
                    container.Children().InsertAtTop(edgeVisual);
                    result.edgeBrush = edge;
                }
            }
        }

        wuxh::ElementCompositionPreview::SetElementChildVisual(hostGrid, container);
        result.host = hostGrid;
        if (track) {
            if (!g_glassEffectHosts) {
                g_glassEffectHosts.emplace();
            }
            g_glassEffectHosts->push_back(result);
        }
    } catch (...) {
        Wh_Log(L"Failed to attach Liquid Glass Composition visual.");
    }

    return result;
}


winrt::com_ptr<IDWriteFactory> GetSharedDWriteFactory() {
    winrt::com_ptr<IDWriteFactory> factory;
    HRESULT hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(factory.put()));
    return SUCCEEDED(hr) ? factory : nullptr;
}

winrt::com_ptr<ID2D1Factory> CreateD2D1Factory() {
    winrt::com_ptr<ID2D1Factory> factory;
    HRESULT hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_MULTI_THREADED,
        __uuidof(ID2D1Factory),
        nullptr,
        reinterpret_cast<void**>(factory.put()));
    return SUCCEEDED(hr) ? factory : nullptr;
}

class XamlPathGeometrySink final : public IDWriteGeometrySink {
public:
    XamlPathGeometrySink(wuxm::PathGeometry const& geometry, float offsetX, float offsetY)
        : m_geometry(geometry), m_offsetX(offsetX), m_offsetY(offsetY) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(ID2D1SimplifiedGeometrySink) ||
            riid == __uuidof(IDWriteGeometrySink)) {
            *ppvObject = static_cast<IDWriteGeometrySink*>(this);
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }

    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE fillMode) noexcept override {
        try {
            m_geometry.FillRule(fillMode == D2D1_FILL_MODE_WINDING
                ? wuxm::FillRule::Nonzero
                : wuxm::FillRule::EvenOdd);
        } catch (...) {}
    }

    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT) noexcept override {}

    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin) noexcept override {
        try {
            m_currentFigure = wuxm::PathFigure();
            m_currentFigure.StartPoint({ startPoint.x + m_offsetX, startPoint.y + m_offsetY });
            m_currentFigure.IsFilled(figureBegin == D2D1_FIGURE_BEGIN_FILLED);
        } catch (...) {
            m_currentFigure = nullptr;
        }
    }

    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F* points, UINT32 pointsCount) noexcept override {
        if (!m_currentFigure || !points) return;
        try {
            auto segs = m_currentFigure.Segments();
            for (UINT32 i = 0; i < pointsCount; ++i) {
                wuxm::LineSegment seg;
                seg.Point({ points[i].x + m_offsetX, points[i].y + m_offsetY });
                segs.Append(seg);
            }
        } catch (...) {}
    }

    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* beziers, UINT32 beziersCount) noexcept override {
        if (!m_currentFigure || !beziers) return;
        try {
            auto segs = m_currentFigure.Segments();
            for (UINT32 i = 0; i < beziersCount; ++i) {
                wuxm::BezierSegment seg;
                seg.Point1({ beziers[i].point1.x + m_offsetX, beziers[i].point1.y + m_offsetY });
                seg.Point2({ beziers[i].point2.x + m_offsetX, beziers[i].point2.y + m_offsetY });
                seg.Point3({ beziers[i].point3.x + m_offsetX, beziers[i].point3.y + m_offsetY });
                segs.Append(seg);
            }
        } catch (...) {}
    }

    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END figureEnd) noexcept override {
        if (!m_currentFigure) return;
        try {
            m_currentFigure.IsClosed(figureEnd == D2D1_FIGURE_END_CLOSED);
            m_geometry.Figures().Append(m_currentFigure);
        } catch (...) {}
        m_currentFigure = nullptr;
    }

    HRESULT STDMETHODCALLTYPE Close() noexcept override { return S_OK; }

private:
    wuxm::PathGeometry m_geometry;
    wuxm::PathFigure m_currentFigure{ nullptr };
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
};

DWriteFontContext CreateDWriteFontContext(
    const wchar_t* fontFamilyName,
    uint16_t weight,
    double emSize,
    int charSpacing = 0)
{
    DWriteFontContext ctx;
    ctx.emSize = emSize;

    auto factory = GetSharedDWriteFactory();
    if (!factory) return ctx;

    winrt::com_ptr<IDWriteFontCollection> collection;
    if (FAILED(factory->GetSystemFontCollection(collection.put(), FALSE)) || !collection) {
        return ctx;
    }

    UINT32 familyIndex = 0;
    BOOL exists = FALSE;
    const wchar_t* candidates[] = {
        fontFamilyName,
        L"Segoe UI Variable Display",
        L"Segoe UI"
    };
    for (const wchar_t* name : candidates) {
        if (!name || !*name) continue;
        if (SUCCEEDED(collection->FindFamilyName(name, &familyIndex, &exists)) && exists) {
            break;
        }
    }
    if (!exists) {
        familyIndex = 0;
    }

    winrt::com_ptr<IDWriteFontFamily> family;
    if (FAILED(collection->GetFontFamily(familyIndex, family.put())) || !family) {
        return ctx;
    }

    winrt::com_ptr<IDWriteFont> font;
    if (FAILED(family->GetFirstMatchingFont(
            static_cast<DWRITE_FONT_WEIGHT>(weight),
            DWRITE_FONT_STRETCH_NORMAL,
            DWRITE_FONT_STYLE_NORMAL,
            font.put())) || !font) {
        return ctx;
    }

    if (FAILED(font->CreateFontFace(ctx.fontFace.put())) || !ctx.fontFace) {
        return ctx;
    }

    DWRITE_FONT_METRICS fm{};
    ctx.fontFace->GetMetrics(&fm);
    ctx.designUnitsPerEm = (fm.designUnitsPerEm > 0) ? (double)fm.designUnitsPerEm : 2048.0;
    double scale = ctx.emSize / ctx.designUnitsPerEm;

    ctx.capHeightDip = (fm.capHeight > 0 ? (double)fm.capHeight : (double)fm.ascent * 0.72) * scale;
    ctx.padX = std::max(8.0, ctx.emSize * 0.08);
    ctx.padY = std::max(10.0, ctx.emSize * 0.10);
    ctx.slotH = ctx.capHeightDip + 2.0 * ctx.padY;
    ctx.baselineY = ctx.padY + ctx.capHeightDip;
    ctx.extraCharSpacingDip = (double)charSpacing * ctx.emSize / 1000.0;

    UINT32 digitCodepoints[10];
    UINT16 digitGlyphs[10]{};
    DWRITE_GLYPH_METRICS digitMetrics[10]{};
    for (int i = 0; i < 10; ++i) digitCodepoints[i] = (UINT32)(L'0' + i);
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(digitCodepoints, 10, digitGlyphs)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(digitGlyphs, 10, digitMetrics, FALSE))) {
        double maxAdv = 0.0;
        for (int i = 0; i < 10; ++i) {
            maxAdv = std::max(maxAdv, (double)digitMetrics[i].advanceWidth * scale);
        }
        ctx.tabularAdvanceDip = (maxAdv > 1.0) ? maxAdv : (ctx.emSize * 0.56);
    } else {
        ctx.tabularAdvanceDip = ctx.emSize * 0.56;
    }

    UINT32 colonCp = (UINT32)L':';
    UINT16 colonGlyph = 0;
    DWRITE_GLYPH_METRICS colonMetric{};
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(&colonCp, 1, &colonGlyph)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&colonGlyph, 1, &colonMetric, FALSE)) &&
        colonMetric.advanceWidth > 0) {
        ctx.colonAdvanceDip = (double)colonMetric.advanceWidth * scale;
    } else {
        ctx.colonAdvanceDip = ctx.emSize * 0.25;
    }

    ctx.d2dFactory = CreateD2D1Factory();
    ctx.valid = true;
    return ctx;
}

void ExtractCleanGlyphRunToXaml(
    IDWriteFontFace* fontFace,
    ID2D1Factory* d2dFactory,
    FLOAT emSize,
    const UINT16* glyphIndices,
    const FLOAT* glyphAdvances,
    const DWRITE_GLYPH_OFFSET* glyphOffsets,
    UINT32 glyphCount,
    wuxm::PathGeometry const& outGeom,
    float offsetX,
    float offsetY)
{
    XamlPathGeometrySink xamlSink(outGeom, offsetX, offsetY);

    if (d2dFactory) {
        winrt::com_ptr<ID2D1PathGeometry> d2dPath;
        if (SUCCEEDED(d2dFactory->CreatePathGeometry(d2dPath.put())) && d2dPath) {
            winrt::com_ptr<ID2D1GeometrySink> d2dSink;
            if (SUCCEEDED(d2dPath->Open(d2dSink.put())) && d2dSink) {
                HRESULT hrGlyph = fontFace->GetGlyphRunOutline(
                    emSize, glyphIndices, glyphAdvances, glyphOffsets, glyphCount,
                    FALSE, FALSE, d2dSink.get());
                HRESULT hrClose = d2dSink->Close();
                if (SUCCEEDED(hrGlyph) && SUCCEEDED(hrClose)) {
                    if (SUCCEEDED(d2dPath->Outline(nullptr, &xamlSink))) {
                        return;
                    }
                }
            }
        }
    }

    fontFace->GetGlyphRunOutline(
        emSize, glyphIndices, glyphAdvances, glyphOffsets, glyphCount,
        FALSE, FALSE, &xamlSink);
}

wuxm::PathGeometry BuildDWriteSingleGlyphGeometry(
    const DWriteFontContext& ctx,
    wchar_t ch,
    double slotW)
{
    wuxm::PathGeometry geom;
    if (!ctx.valid || !ctx.fontFace) return geom;

    UINT32 cp = (UINT32)ch;
    UINT16 gid = 0;
    if (FAILED(ctx.fontFace->GetGlyphIndices(&cp, 1, &gid))) return geom;

    DWRITE_GLYPH_METRICS gm{};
    double glyphAdvDip = (ch == L':') ? ctx.colonAdvanceDip : ctx.tabularAdvanceDip;
    if (SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&gid, 1, &gm, FALSE)) && gm.advanceWidth > 0) {
        glyphAdvDip = (double)gm.advanceWidth * ctx.emSize / ctx.designUnitsPerEm;
    }

    float offsetX = (float)((slotW - glyphAdvDip) * 0.5);
    float offsetY = (float)(ctx.baselineY - (ch == L':' ? ctx.capHeightDip * 0.07 : 0.0));

    FLOAT adv = (FLOAT)glyphAdvDip;
    DWRITE_GLYPH_OFFSET go{ 0.0f, 0.0f };
    ExtractCleanGlyphRunToXaml(
        ctx.fontFace.get(), ctx.d2dFactory.get(), (FLOAT)ctx.emSize, &gid, &adv, &go, 1, geom, offsetX, offsetY);
    return geom;
}

wuxm::PathGeometry BuildDWriteStringGeometry(
    const DWriteFontContext& ctx,
    const std::wstring& text,
    double rowW,
    int alignMode)
{
    wuxm::PathGeometry geom;
    if (!ctx.valid || !ctx.fontFace || text.empty()) return geom;

    UINT32 count = (UINT32)text.size();
    std::vector<UINT32> codepoints(count);
    std::vector<UINT16> glyphs(count, 0);
    std::vector<DWRITE_GLYPH_METRICS> metrics(count);
    for (UINT32 i = 0; i < count; ++i) codepoints[i] = (UINT32)text[i];

    if (FAILED(ctx.fontFace->GetGlyphIndices(codepoints.data(), count, glyphs.data()))) {
        return geom;
    }
    bool hasMetrics = SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(glyphs.data(), count, metrics.data(), FALSE));
    double scale = ctx.emSize / ctx.designUnitsPerEm;

    std::vector<FLOAT> advances(count);
    std::vector<DWRITE_GLYPH_OFFSET> offsets(count, DWRITE_GLYPH_OFFSET{ 0.0f, 0.0f });
    double totalW = 0.0;
    for (UINT32 i = 0; i < count; ++i) {
        double rawAdv = (hasMetrics && metrics[i].advanceWidth > 0)
            ? ((double)metrics[i].advanceWidth * scale)
            : ctx.tabularAdvanceDip;
        double cellAdv = ctx.tabularAdvanceDip;
        offsets[i].advanceOffset = (FLOAT)((cellAdv - rawAdv) * 0.5);
        double step = cellAdv + (i + 1 < count ? ctx.extraCharSpacingDip : 0.0);
        advances[i] = (FLOAT)step;
        totalW += step;
    }

    double startX = (rowW - totalW) * 0.5;
    if (alignMode < 0) startX = ctx.padX;
    else if (alignMode > 0) startX = std::max(ctx.padX, rowW - ctx.padX - totalW);

    ExtractCleanGlyphRunToXaml(
        ctx.fontFace.get(),
        ctx.d2dFactory.get(),
        (FLOAT)ctx.emSize,
        glyphs.data(),
        advances.data(),
        offsets.data(),
        count,
        geom,
        (float)startX,
        (float)ctx.baselineY);
    return geom;
}

void UpdateClearlineClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_glassDigitSlots || !g_glassDWriteCtx || !g_glassDWriteCtx->valid) return;

    bool showSec = g_settings.showSeconds;
    wchar_t chars[8] = {
        (wchar_t)(L'0' + (displayHour / 10)),
        (wchar_t)(L'0' + (displayHour % 10)),
        L':',
        (wchar_t)(L'0' + (minute / 10)),
        (wchar_t)(L'0' + (minute % 10)),
        L':',
        (wchar_t)(L'0' + (second / 10)),
        (wchar_t)(L'0' + (second % 10))
    };

    bool hideLeadingZero = is12h && (displayHour < 10);
    size_t count = std::min(g_glassDigitSlots->size(), showSec ? (size_t)8 : (size_t)5);
    const auto& ctx = *g_glassDWriteCtx;

    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_glassDigitSlots)[i];
        if (!slot.container || !slot.mainPath) continue;

        if (i == 0 && hideLeadingZero) {
            slot.container.Visibility(wux::Visibility::Collapsed);
            slot.lastChar = 0;
            continue;
        }
        slot.container.Visibility(wux::Visibility::Visible);

        wchar_t ch = chars[i];
        if (slot.lastChar == ch) continue;
        slot.lastChar = ch;

        double slotW = slot.mainPath.Width();
        slot.mainPath.Data(BuildDWriteSingleGlyphGeometry(ctx, ch, slotW));
        if (slot.maskPath != slot.mainPath) slot.maskPath.Data(BuildDWriteSingleGlyphGeometry(ctx, ch, slotW));

        try {
            auto mask = slot.maskPath.GetAlphaMask();
            if (slot.effectHost.edgeBrush) slot.effectHost.edgeBrush.SetSourceParameter(L"Mask", mask);
            if (slot.effectHost.maskBrush) {
                slot.effectHost.maskBrush.Mask(mask);
            }
            if (slot.effectHost.dropShadow) {
                slot.effectHost.dropShadow.Mask(mask);
            }
        } catch (...) {}
    }
}

void UpdateStackedRow(int value, bool changed, std::wstring& shown,
                      const wuxs::Path& path, const wuxs::Path& maskPath,
                      const std::optional<DWriteFontContext>& font,
                      const std::optional<GlassEffectHost>& glass,
                      const wuxc::TextBlock& text, const wuxc::TextBlock& shadow) {
    if (!changed && !shown.empty()) return;

    WCHAR digits[8];
    swprintf_s(digits, L"%02d", value);

    if (path && font && font->valid) {
        path.Data(BuildDWriteStringGeometry(*font, digits, g_stackedGlassRowW, g_stackedGlassAlign));
        if (maskPath != path) {
            maskPath.Data(BuildDWriteStringGeometry(*font, digits, g_stackedGlassRowW, g_stackedGlassAlign));
        }
        if (glass) {
            try {
                auto mask = maskPath.GetAlphaMask();
                if (glass->maskBrush) glass->maskBrush.Mask(mask);
                if (glass->edgeBrush) glass->edgeBrush.SetSourceParameter(L"Mask", mask);
                if (glass->dropShadow) glass->dropShadow.Mask(mask);
            } catch (...) {}
        }
    } else if (text) {
        text.Text(digits);
        if (shadow) shadow.Text(digits);
    } else {
        return;
    }
    shown = digits;
}

void UpdateStackedClock(int displayHour, int minute, bool hourChanged, bool minuteChanged) {
    UpdateStackedRow(displayHour, hourChanged, g_timeCache.lastStackedHour, g_stackedHourPath, g_stackedHourMask,
                     g_stackedHourDWrite, g_stackedHourGlass, g_stackedHourText, g_stackedHourShadow);
    UpdateStackedRow(minute, minuteChanged, g_timeCache.lastStackedMin, g_stackedMinPath,
                     g_stackedMinMask, g_stackedMinDWrite, g_stackedMinGlass, g_stackedMinText, g_stackedMinShadow);
}

wux::UIElement BuildClearlineClock() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkClearlineClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = (g_settings.clockAlignment == L"left" || g_settings.clockAlignment == L"bottomLeft");
    bool isRight = (g_settings.clockAlignment == L"right");
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    auto tAlign = isLeft ? wux::TextAlignment::Left
                : (isRight ? wux::TextAlignment::Right : wux::TextAlignment::Center);
    Look look = g_settings.look;
    look.clear = g_settings.clearline.clear;
    int glassLevel = ClearLevel(GetEffectiveLiquidGlass(L"clearline"), look.clear);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(hAlign);

    const wchar_t* clearlineFont = g_settings.clearline.fontFamily.empty()
        ? L"Segoe UI Variable Display"
        : g_settings.clearline.fontFamily.c_str();
    auto clearlineWeight = ResolveFontWeight(g_settings.clearline.fontWeight, winrt::Windows::UI::Text::FontWeights::SemiBold());
    wu::Color clearlineTextColor = g_settings.clearline.hasCustomTextColor
        ? g_settings.clearline.textColor
        : wu::Colors::White();
    wu::Color clearlineDateColor = g_settings.clearline.hasCustomTextColor
        ? wu::ColorHelper::FromArgb(240, clearlineTextColor.R, clearlineTextColor.G, clearlineTextColor.B)
        : wu::ColorHelper::FromArgb(240, 255, 255, 255);

    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::Grid dateLayerGrid;
        dateLayerGrid.HorizontalAlignment(hAlign);
        dateLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 6.0 });

        double dateFontSize = (double)g_settings.clockFontSize * 0.23;
        if (dateFontSize < 18.0) dateFontSize = 18.0;

        auto buildHeaderRow = [&](bool isShadow) {
            wuxc::StackPanel row;
            row.Orientation(wuxc::Orientation::Horizontal);
            row.HorizontalAlignment(hAlign);
            row.VerticalAlignment(wux::VerticalAlignment::Center);
            if (isShadow) {
                row.Margin(wux::Thickness{ 0.0, 1.5, 0.0, 0.0 });
            }

            if (g_settings.showDateCapsule) {
                wuxc::TextBlock dateText;
                if (!isShadow) {
                    dateText.Name(L"WindhawkClearlineDateText");
                }
                dateText.FontSize(dateFontSize);
                dateText.FontFamily(wuxm::FontFamily(clearlineFont));
                dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                dateText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(clearlineDateColor));
                dateText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(dateText);

                if (isShadow) {
                    g_clearlineDateShadow = dateText;
                } else {
                    g_clearlineDateText = dateText;
                }
            }

            if (g_settings.showDateCapsule && is12h) {
                wuxc::TextBlock sepText;
                sepText.Text(L"  •  ");
                sepText.FontSize(dateFontSize * 0.92);
                sepText.FontFamily(wuxm::FontFamily(clearlineFont));
                sepText.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
                sepText.Foreground(wuxm::SolidColorBrush(
                    isShadow
                        ? wu::ColorHelper::FromArgb(50, 0, 0, 0)
                        : wu::ColorHelper::FromArgb(150, clearlineTextColor.R, clearlineTextColor.G, clearlineTextColor.B)));
                sepText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(sepText);
            }

            if (is12h) {
                wuxc::TextBlock ampmText;
                if (!isShadow) {
                    ampmText.Name(L"WindhawkClearlineAmPmText");
                }
                ampmText.FontSize(dateFontSize * 0.92);
                ampmText.FontFamily(wuxm::FontFamily(clearlineFont));
                ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                ampmText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(clearlineDateColor));
                ampmText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(ampmText);

                if (isShadow) {
                    g_clearlineAmPmShadow = ampmText;
                } else {
                    g_ampmTextBlock = ampmText;
                }
            }

            return row;
        };

        if (g_settings.clearline.showShadow) {
            dateLayerGrid.Children().Append(buildHeaderRow(true));
        }
        dateLayerGrid.Children().Append(buildHeaderRow(false));
        dateLayerGrid.Opacity(look.Of(kDate));
        verticalLayout.Children().Append(dateLayerGrid);
    }

    double timeFontSize = (double)g_settings.clockFontSize * 1.55;
    auto dwCtx = CreateDWriteFontContext(clearlineFont, clearlineWeight.Weight, timeFontSize, 0);

    if (dwCtx.valid) {
        g_glassDWriteCtx = dwCtx;
        bool showSec = g_settings.showSeconds;
        size_t slotCount = showSec ? 8 : 5;
        g_glassDigitSlots.emplace();
        g_glassDigitSlots->reserve(slotCount);

        wuxc::StackPanel digitsRow;
        digitsRow.Orientation(wuxc::Orientation::Horizontal);
        digitsRow.HorizontalAlignment(hAlign);
        digitsRow.VerticalAlignment(wux::VerticalAlignment::Center);
        digitsRow.Spacing(0.0);

        double rimThickness = std::clamp(timeFontSize * 0.011, 1.2, 2.2);
        double slotOverlapX = dwCtx.padX;

        for (size_t i = 0; i < slotCount; ++i) {
            bool isColon = (i == 2 || i == 5);
            wchar_t seedChar = isColon ? L':' : L'0';
            double adv = isColon ? dwCtx.colonAdvanceDip : dwCtx.tabularAdvanceDip;
            double slotW = adv + 2.0 * dwCtx.padX;

            wuxc::Grid slotContainer;
            slotContainer.Width(slotW);
            slotContainer.Height(dwCtx.slotH);
            slotContainer.Margin(wux::Thickness{ -slotOverlapX, 0.0, -slotOverlapX, 0.0 });

            wuxc::Grid glassHost;
            glassHost.Width(slotW);
            glassHost.Height(dwCtx.slotH);
            slotContainer.Children().Append(glassHost);

            wuxs::Path path;
            path.Width(slotW);
            path.Height(dwCtx.slotH);
            path.Stretch(wuxm::Stretch::None);
            StyleGlassFace(path, clearlineTextColor, glassLevel, rimThickness, glassLevel > 0, look);
            path.Data(BuildDWriteSingleGlyphGeometry(dwCtx, seedChar, slotW));
            slotContainer.Children().Append(path);
            auto maskPath = AddGlassMask(slotContainer, path, clearlineTextColor, glassLevel, rimThickness,
                                         glassLevel > 0, look, [&] {
                                             return BuildDWriteSingleGlyphGeometry(dwCtx, seedChar, slotW);
                                         });

            GlassDigitSlot slot;
            slot.container = slotContainer;
            slot.glassHost = glassHost;
            slot.mainPath = path;
            slot.maskPath = maskPath;
            slot.lastChar = 0;
            slot.effectHost = AttachLiquidGlassBackdrop(
                glassHost,
                maskPath.GetAlphaMask(),
                glassLevel,
                look,
                g_settings.clearline.showShadow,
                18.0f,
                4.0f);

            g_glassDigitSlots->push_back(std::move(slot));
            digitsRow.Children().Append(slotContainer);
        }

        digitsRow.Opacity(look.Of(kDigits));
        verticalLayout.Children().Append(digitsRow);
    } else {
        wuxc::Grid timeLayerGrid;
        timeLayerGrid.HorizontalAlignment(hAlign);

        if (g_settings.clearline.showShadow) {
            wuxc::TextBlock timeShadow;
            timeShadow.FontSize(timeFontSize);
            timeShadow.FontFamily(wuxm::FontFamily(clearlineFont));
            timeShadow.FontWeight(clearlineWeight);
            timeShadow.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 0, 0, 0)));
            timeShadow.HorizontalAlignment(hAlign);
            timeShadow.TextAlignment(tAlign);
            timeShadow.Margin(wux::Thickness{ 0.0, 3.5, 0.0, 0.0 });
            wuxd::Typography::SetNumeralAlignment(timeShadow, wux::FontNumeralAlignment::Tabular);
            timeLayerGrid.Children().Append(timeShadow);
            g_clearlineTimeShadow = timeShadow;
        }

        wuxc::TextBlock timeText;
        timeText.Name(L"WindhawkClearlineTimeText");
        timeText.FontSize(timeFontSize);
        timeText.FontFamily(wuxm::FontFamily(clearlineFont));
        timeText.FontWeight(clearlineWeight);
        timeText.Foreground(wuxm::SolidColorBrush(clearlineTextColor));
        timeText.HorizontalAlignment(hAlign);
        timeText.TextAlignment(tAlign);
        wuxd::Typography::SetNumeralAlignment(timeText, wux::FontNumeralAlignment::Tabular);
        timeText.Text(L"00:00");
        timeLayerGrid.Children().Append(timeText);
        g_clearlineTimeText = timeText;

        timeLayerGrid.Opacity(look.Of(kDigits));
        verticalLayout.Children().Append(timeLayerGrid);
    }

    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(isLeft);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}


inline winrt::Windows::Foundation::Point Pt(double x, double y) {
    return { (float)x, (float)y };
}

bool ParseAsciiDouble(const char*& p, double& outVal) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',') ++p;
    if (!*p) return false;
    bool neg = false;
    if (*p == '-') { neg = true; ++p; }
    else if (*p == '+') { ++p; }
    if (!(*p >= '0' && *p <= '9') && *p != '.') return false;
    double val = 0.0;
    while (*p >= '0' && *p <= '9') {
        val = val * 10.0 + (double)(*p - '0');
        ++p;
    }
    if (*p == '.') {
        ++p;
        double frac = 0.1;
        while (*p >= '0' && *p <= '9') {
            val += (double)(*p - '0') * frac;
            frac *= 0.1;
            ++p;
        }
    }
    outVal = neg ? -val : val;
    return true;
}

struct VectorGlyphData {
    double advanceRatio;
    const char* pathData;
};

static constexpr VectorGlyphData kStencilGlyphs[11] = {
    { 0.8821, "M 250.8 499.4 Q 250.8 358.2 287.1 274.8 Q 323.4 192.1 390 169.9 Q 414.2 160.5 414.2 138.3 L 414.2 25.4 Q 414.2 11.9 408.1 5.9 Q 401.4 -0.2 383.2 1.8 Q 278.4 15.3 203.7 77.8 Q 128.4 141 86.7 248.6 Q 45.7 355.5 45.7 499.4 Q 45.7 643.3 86.7 749.5 Q 127.7 856.4 203.7 920.3 Q 280.4 984.8 383.2 997.6 Q 401.4 999.6 408.1 993.6 Q 414.2 987.5 414.2 974.1 L 414.2 861.1 Q 414.2 838.9 390 828.8 Q 323.4 807.3 287.1 724 Q 250.8 641.3 250.8 499.4 Z M 631.3 499.4 Q 631.3 640.6 595.7 724 Q 559.4 806.7 492.2 828.8 Q 468 838.9 468 861.1 L 468 974.1 Q 468 987.5 474.7 993.6 Q 481.4 999.6 498.9 997.6 Q 602.4 984.8 679.1 920.3 Q 755.1 856.4 796.1 749.5 Q 837.1 643.3 837.1 499.4 Q 837.1 355.5 796.1 248.6 Q 754.4 141 679.1 77.8 Q 604.4 15.3 498.9 1.8 Q 481.4 -0.2 474.7 5.9 Q 468 11.9 468 25.4 L 468 138.3 Q 468 160.5 492.2 169.9 Q 559.4 192.1 595.7 274.8 Q 631.3 359.5 631.3 499.4 Z" },
    { 0.5601, "M 310 984.8 L 445.1 984.8 Q 477.4 984.8 477.4 951.9 L 477.4 47.6 Q 477.4 14.6 444.4 14.6 L 309.3 14.6 Q 277 14.6 277 47.6 L 277 951.9 Q 277 984.8 310 984.8 Z M 70.6 340 L 197 252 Q 213.8 240.5 220.5 229.8 Q 227.3 219 227.3 196.2 L 227.3 98.7 Q 227.3 79.2 213.1 73.1 Q 199 67.1 184.2 77.2 L 55.8 167.2 Q 25.5 188.8 25.5 228.4 L 25.5 321.9 Q 25.5 340 40.3 344.8 Q 55.8 350.8 70.6 340 Z" },
    { 0.8129, "M 355 164.6 Q 379.9 156.5 379.9 132.3 L 379.9 25.4 Q 379.9 -2.9 350.3 1.2 Q 266.9 11.3 201.7 48.9 Q 137.8 85.9 98.8 144.4 Q 59.8 201.5 51.8 274.8 Q 49.8 297 57.8 305.8 Q 65.9 314.5 80.7 314.5 L 209.1 314.5 Q 220.5 314.5 229.9 308.4 Q 238.7 302.4 241.4 284.2 Q 248.1 239.9 279 208.3 Q 307.9 178 355 164.6 Z M 94.8 984.8 L 133.1 984.8 Q 146.6 984.8 155.3 980.1 Q 166.1 975.4 172.1 969.4 L 539.9 625.8 Q 628.7 541.8 674.4 484.6 Q 719.4 427.5 736.9 379 Q 753.7 332.6 753.7 281.5 Q 753.7 204.2 717.4 143.7 Q 680.4 83.2 615.9 46.2 Q 549.3 8.6 462.6 0.5 Q 433.7 -2.2 433.7 26.1 L 433.7 134.3 Q 433.7 155.8 454.5 162.5 Q 485.4 171.3 509 190.8 Q 530.5 209.6 543.9 235.2 Q 556 261.4 556 294.3 Q 556 326.6 543.3 356.9 Q 530.5 387.1 496.9 426.8 Q 464.6 464.4 401.4 524.9 L 90.1 820.8 Q 71.9 836.9 66.6 851.7 Q 61.9 865.2 61.9 886 L 61.9 951.9 Q 61.9 984.8 94.8 984.8 Z M 299.2 984.8 L 734.9 984.8 Q 767.2 984.8 767.2 951.9 L 767.2 855.7 Q 767.2 823.5 734.9 823.5 L 434.3 823.5 Q 408.1 823.5 391.3 838.3 L 283.7 936.4 Q 270.3 947.9 270.3 961.3 Q 270.3 970.7 277.7 978.1 Q 284.4 984.8 299.2 984.8 Z" },
    { 0.8337, "M 98.2 289.6 L 219.9 289.6 Q 245.4 289.6 254.2 264.7 Q 265.6 222.4 293.8 198.2 Q 322.7 172.6 367.1 162.5 Q 390.6 156.5 390.6 130.3 L 390.6 24.7 Q 390.6 11.3 384.6 4.5 Q 377.9 -1.5 359.7 0.5 Q 281 9.2 217.8 43.5 Q 156 76.5 117 130.9 Q 78.7 183.4 67.2 255.3 Q 64.5 274.8 74.6 282.2 Q 84 289.6 98.2 289.6 Z M 363.1 999 Q 381.2 1000.3 387.9 994.2 Q 394 988.2 394 974.7 L 394 869.9 Q 394 857.1 389.3 849.7 Q 383.9 841.6 369.8 838.3 Q 334.2 830.9 310 816.7 Q 283.1 801.3 266.3 780.4 Q 248.1 758.3 241.4 734 Q 233.3 709.8 209.1 709.8 L 77.3 709.8 Q 64.5 709.8 53.8 717.2 Q 43 724 47.1 745.5 Q 57.8 813.4 100.2 867.8 Q 142.5 923.7 208.4 955.9 Q 277.7 990.2 363.1 999 Z M 479.4 999 Q 575.5 990.2 648.2 951.2 Q 719.4 914.2 759.1 853.1 Q 798.8 791.9 798.8 715.9 Q 798.8 638.6 757.1 578.7 Q 714 519.6 639.4 488.6 Q 629.3 483.3 629.3 475.2 Q 629.3 467.8 640.8 460.4 Q 698.6 428.1 730.9 375.7 Q 762.5 323.9 762.5 256.7 Q 762.5 186.7 728.2 132.3 Q 692.5 77.8 629.3 43.5 Q 565.5 9.9 475.4 0.5 Q 458.5 -1.5 451.2 4.5 Q 444.4 11.3 444.4 24.7 L 444.4 132.3 Q 444.4 155.8 468.6 163.9 Q 498.9 170.6 522.4 186.7 Q 544.6 203.6 556 225.7 Q 567.5 249.9 567.5 280.2 Q 567.5 319.9 547.3 350.1 Q 527.1 380.4 490.1 396.5 Q 453.8 413.3 402.7 413.3 L 324.1 413.3 Q 291.1 413.3 291.1 445.6 L 291.1 531.7 Q 291.1 564.6 324.1 564.6 L 405.4 564.6 Q 495.5 564.6 546 600.9 Q 595.7 638.6 595.7 705.1 Q 595.7 739.4 580.2 767 Q 565.5 793.9 537.2 811.4 Q 510.3 829.5 471.3 837.6 Q 457.9 841 453.2 848.3 Q 447.8 857.1 447.8 869.9 L 447.8 974.7 Q 447.8 988.2 454.5 994.2 Q 461.2 1000.3 479.4 999 Z" },
    { 0.8492, "M 65.2 806.7 L 431 806.7 Q 463.3 806.7 463.3 773.7 L 463.3 678.9 Q 463.3 646 431 646 L 238.7 646 Q 226.6 646 222.6 639.2 Q 218.5 632.5 225.9 621.1 L 443.1 276.2 Q 457.2 254.7 460.6 239.2 Q 463.3 225.7 463.3 200.9 L 463.3 52.9 Q 463.3 22 435.7 22 Q 422.9 22 416.2 28.7 Q 407.4 36.1 398.7 50.9 L 47.1 612.3 Q 32.3 635.2 32.3 662.8 L 32.3 773.7 Q 32.3 806.7 65.2 806.7 Z M 550 984.8 L 675 984.8 Q 707.3 984.8 707.3 951.9 L 707.3 830.9 Q 707.3 806.7 731.5 806.7 L 801.4 806.7 Q 833.7 806.7 833.7 773.7 L 833.7 678.9 Q 833.7 646 801.4 646 L 731.5 646 Q 707.3 646 707.3 621.8 L 707.3 47.6 Q 707.3 14.6 674.4 14.6 L 550 14.6 Q 517 14.6 517 47.6 L 517 951.9 Q 517 984.8 550 984.8 Z" },
    { 0.8216, "M 359.7 176 L 698.6 176 Q 730.9 176 730.9 143 L 730.9 46.9 Q 730.9 14.6 698.6 14.6 L 369.1 14.6 Q 337.5 14.6 334.8 45.6 L 327.4 142.4 Q 324.1 176 359.7 176 Z M 465.9 834.9 Q 452.5 838.9 447.1 846.3 Q 442.4 853.7 442.4 867.2 L 442.4 974.1 Q 442.4 987.5 449.8 993.6 Q 456.5 1000.3 475.4 997.6 Q 570.8 986.2 640.1 941.8 Q 711.4 896.1 750.4 824.8 Q 790 752.9 790 662.1 Q 790 568.6 748.3 496.7 Q 706.6 426.1 632.7 384.4 Q 559.4 344.1 462.6 344.1 Q 412.2 344.1 365.8 357.5 Q 319.4 371.6 285.1 394.5 Q 271 403.2 262.2 399.9 Q 252.8 397.2 254.2 381.7 L 280.4 53.6 Q 281.7 34.1 275 24.7 Q 267.6 14.6 248.1 14.6 L 158.7 14.6 Q 133.8 14.6 123 25.4 Q 111.6 36.8 109.6 56.3 L 70.6 547.1 Q 67.9 584.1 102.2 584.1 L 212.5 584.1 Q 226.6 584.1 237.3 578.7 Q 248.8 572.7 254.2 565.3 Q 285.8 524.9 325.4 507.5 Q 365.8 489.3 414.8 489.3 Q 468 489.3 509.6 511.5 Q 550 533.7 572.8 572.7 Q 595.7 611.7 595.7 663.4 Q 595.7 706.5 580.2 742.8 Q 563.4 779.8 535.2 802 Q 504.9 826.2 465.9 834.9 Z M 364.4 834.9 Q 320 824.8 289.1 795.9 Q 257.5 766.3 246.8 728.7 Q 242 714.5 232.6 710.5 Q 222.6 707.2 213.8 707.2 L 83.4 706.5 Q 48.4 706.5 53.1 742.8 Q 64.5 810.7 104.2 864.5 Q 143.2 918.3 208.4 953.9 Q 273 989.5 356.3 998.3 Q 375.2 1000.3 381.9 993.6 Q 388.6 987.5 388.6 974.1 L 388.6 866.5 Q 388.6 855.1 383.2 846.3 Q 377.9 838.3 364.4 834.9 Z" },
    { 0.8667, "M 507.6 1.2 Q 478 -2.2 478 30.1 L 478 127.6 Q 478 143.7 483.4 152.5 Q 488.8 161.9 504.3 166.6 Q 537.2 171.3 560.7 192.1 Q 584.3 212.3 598.4 241.9 Q 615.9 269.4 648.2 269.4 L 770.5 269.4 Q 784 269.4 795.4 260 Q 806.8 250.6 800.8 231.8 Q 771.2 133 695.2 73.1 Q 617.9 11.9 507.6 1.2 Z M 392.7 1.2 Q 284.4 14.6 206.4 79.2 Q 129.1 143.7 87.4 252.6 Q 45.7 362.2 45.7 508.1 Q 45.7 600.9 63.9 679.6 Q 82 758.3 120.4 822.8 Q 164.1 895.4 233.3 941.8 Q 301.9 988.2 396 999.6 Q 421.6 1001.6 421.6 976.1 L 421.6 868.5 Q 421.6 846.3 396.7 838.3 Q 360.4 828.2 332.1 804 Q 303.9 779.8 287.8 744.8 Q 271.6 710.5 271.6 669.5 Q 271.6 620.4 295.8 582.1 Q 318.7 543.8 359.7 521.6 Q 399.4 500.1 449.1 500.1 Q 499.6 500.1 540.6 521.6 Q 580.9 544.4 603.8 582.8 Q 626.6 621.8 626.6 671.5 Q 626.6 711.9 610.5 745.5 Q 594.4 780.4 566.1 803.3 Q 537.9 827.5 501.6 837.6 Q 478 845 478 871.2 L 478 976.1 Q 478 1003 503.6 999.6 Q 596.4 988.9 670.3 942.5 Q 742.3 896.8 783.3 824.8 Q 824.3 752.9 824.3 660.8 Q 824.3 570.7 784 498.7 Q 743 428.1 670.3 387.1 Q 597.7 346.8 501.6 346.8 Q 452.5 346.8 410.1 357.5 Q 365.1 369 331.5 389.1 Q 296.5 409.3 268.3 440.9 Q 258.9 450.3 250.8 446.9 Q 242.7 443.6 243.4 431.5 Q 248.8 363.6 265.6 308.4 Q 282.4 253.3 315.3 215.7 Q 347.6 177.3 394 164.6 Q 421.6 156.5 421.6 128.3 L 421.6 28.1 Q 421.6 -2.9 392.7 1.2 Z" },
    { 0.7564, "M 68.6 176 L 453.8 176 Q 473.3 176 483.4 155.8 L 543.3 40.2 Q 549.3 28.7 545.3 21.3 Q 540.6 14.6 529.1 14.6 L 68.6 14.6 Q 35.6 14.6 35.6 46.9 L 35.6 143 Q 35.6 176 68.6 176 Z M 154 984.8 L 292.5 984.8 Q 324.1 984.8 339.5 954.6 L 711.4 217 Q 723.5 191.5 726.1 175.3 Q 729.5 155.1 729.5 138.3 L 729.5 46.9 Q 729.5 14.6 697.2 14.6 L 626.6 14.6 Q 610.5 14.6 603.8 26.7 L 131.8 946.5 Q 123.7 962 129.8 973.4 Q 135.1 984.8 154 984.8 Z" },
    { 0.8492, "M 366.4 999 Q 384.6 1000.3 391.3 994.2 Q 398 989.5 398 975.4 L 398 874.6 Q 398 862.5 393.3 855.7 Q 388.6 849 374.5 845 Q 314.7 832.9 279.7 794.6 Q 243.4 757.6 243.4 703.8 Q 243.4 650 279.7 610.3 Q 316 570.7 376.5 559.9 Q 398 554.5 398 534.4 L 398 429.5 Q 398 418 392.7 412.7 Q 388.6 408.6 376.5 405.3 Q 328.8 394.5 299.2 359.5 Q 269.6 325.9 269.6 278.2 Q 269.6 231.8 297.9 198.8 Q 326.1 166.6 372.5 154.5 Q 387.3 149.8 392.7 142.4 Q 398 135.6 398 124.2 L 398 24 Q 398 10.6 391.3 4.5 Q 384.6 -1.5 367.1 0.5 Q 279.7 9.2 211.8 45.6 Q 145.9 80.5 108.2 136.3 Q 70.6 192.1 70.6 261.4 Q 70.6 323.2 101.5 372.3 Q 131.8 421.4 186.2 457 Q 197.7 464.4 197.7 472.5 Q 197.7 481.9 185.6 488.6 Q 117.7 523.6 78 581.4 Q 39 639.2 39 715.2 Q 39 793.2 80 853.1 Q 121 914.9 195 951.9 Q 270.3 990.2 366.4 999 Z M 482.8 999 Q 580.2 990.2 655.5 951.9 Q 728.2 914.9 769.8 853.1 Q 810.9 793.2 810.9 715.2 Q 810.9 639.2 771.9 581.4 Q 732.9 524.3 664.3 488.6 Q 652.2 481.9 652.2 472.5 Q 652.2 463.8 662.9 457 Q 718.1 422.1 748.3 372.3 Q 778.6 323.2 778.6 261.4 Q 778.6 191.5 741.6 136.3 Q 704 80.5 638.1 45.6 Q 570.2 9.2 482.8 0.5 Q 464.6 -1.5 458.5 4.5 Q 451.8 10.6 451.8 24 L 451.8 124.2 Q 451.8 135.6 457.2 142.4 Q 462.6 149.8 477.4 154.5 Q 523.1 166.6 551.3 198.8 Q 579.6 231.8 579.6 278.2 Q 579.6 326.6 550.7 359.5 Q 521.1 394.5 473.3 405.3 Q 461.2 408.6 457.2 412.7 Q 451.8 418 451.8 429.5 L 451.8 534.4 Q 451.8 554.5 473.3 559.9 Q 533.9 570.7 570.2 610.3 Q 605.8 650 605.8 703.8 Q 605.8 756.9 570.2 794.6 Q 535.2 832.9 475.4 845 Q 461.2 849 456.5 855.7 Q 451.8 862.5 451.8 874.6 L 451.8 975.4 Q 451.8 989.5 458.5 994.2 Q 465.3 1000.3 482.8 999 Z" },
    { 0.8667, "M 359 999 Q 388.6 1002.3 388.6 970 L 388.6 871.9 Q 388.6 855.7 383.9 847 Q 379.2 838.9 362.4 833.6 Q 329.5 827.5 305.9 807.3 Q 282.4 787.2 268.3 757.6 Q 250.8 730 218.5 730 L 96.1 730 Q 82.7 730 71.9 738.8 Q 59.8 748.2 65.9 768.3 Q 95.5 866.5 172.1 926.3 Q 248.8 985.5 359 999 Z M 474 998.3 Q 582.9 985.5 660.9 920.3 Q 738.2 855.7 779.9 746.8 Q 820.9 638.6 820.9 491.3 Q 820.9 398.5 802.8 319.9 Q 784.6 241.2 746.3 176.7 Q 702.6 104 634 57.7 Q 564.8 11.9 470.6 0.5 Q 445.1 -2.9 445.1 24 L 445.1 130.9 Q 445.1 153.1 470 161.2 Q 506.3 171.3 534.5 195.5 Q 562.8 219.7 578.9 254 Q 595 289.6 595 330.6 Q 595 378.4 571.5 417.4 Q 547.3 456.4 507.6 477.9 Q 467.3 500.1 417.5 500.1 Q 367.1 500.1 326.8 477.9 Q 286.4 455.7 263.6 416.7 Q 240 377.7 240 327.9 Q 240 287.6 256.2 253.3 Q 273 219 300.5 196.2 Q 329.5 172.6 365.1 162.5 Q 388.6 154.5 388.6 128.3 L 388.6 23.4 Q 388.6 -2.9 363.1 0.5 Q 269.6 11.3 197 57 Q 125.1 102 83.4 175.3 Q 42.4 247.3 42.4 339.4 Q 42.4 429.5 83.4 500.7 Q 123.7 572 197 612.3 Q 268.9 653.4 365.1 653.4 Q 412.2 653.4 456.5 641.9 Q 501.6 630.5 535.9 610.3 Q 571.5 588.8 598.4 559.2 Q 607.8 548.5 615.9 551.8 Q 624.6 555.2 623.3 568.6 Q 619.2 633.2 601.8 690.3 Q 583.6 746.1 552 783.8 Q 520.4 821.5 472.7 834.9 Q 445.1 844.3 445.1 871.2 L 445.1 972.1 Q 445.1 1002.3 474 998.3 Z" },
    { 0.3187, "M 159.3 377.7 Q 205.1 377.7 236.7 346.1 Q 268.3 314.5 268.3 268.8 Q 268.3 223.7 236.7 192.1 Q 205.1 160.5 159.3 160.5 Q 114.3 160.5 82.7 192.1 Q 50.4 223.7 50.4 268.8 Q 50.4 315.2 82.7 346.1 Q 114.3 377.7 159.3 377.7 Z M 159.3 858.4 Q 205.7 858.4 236.7 826.2 Q 268.3 794.6 268.3 749.5 Q 268.3 705.1 236.7 672.2 Q 205.1 640.6 159.3 640.6 Q 114.3 640.6 82.7 672.2 Q 50.4 704.5 50.4 749.5 Q 50.4 795.2 82.7 826.2 Q 114.3 858.4 159.3 858.4 Z" },
};

static constexpr VectorGlyphData kTallGlyphs[11] = {
    { 0.3388, "M 170.4 1000 Q 132.1 1000 101.3 982.9 Q 70.5 965.8 53 931.9 Q 35.6 898 35.6 848 L 35.6 152 Q 35.6 102 53 68.1 Q 70.5 34.2 101.3 17.1 Q 132.1 0 170.4 0 Q 208.8 0 238.9 17.1 Q 269 34.2 286.1 68.1 Q 303.2 102 303.2 152 L 303.2 848 Q 303.2 898 286.1 931.9 Q 269 965.8 238.9 982.9 Q 208.8 1000 170.4 1000 Z M 169.1 927.4 Q 186.2 927.4 198.2 918.9 Q 210.1 910.3 216.3 893.9 Q 222.5 877.5 222.5 854.9 L 222.5 145.1 Q 222.5 122.5 216.3 106.1 Q 210.1 89.7 198.2 81.1 Q 186.2 72.6 169.1 72.6 Q 152.6 72.6 140.7 81.1 Q 128.7 89.7 122.2 106.1 Q 115.7 122.5 115.7 145.1 L 115.7 854.9 Q 115.7 877.5 122.2 893.9 Q 128.7 910.3 140.7 918.9 Q 152.6 927.4 169.1 927.4 Z" },
    { 0.2444, "M 123.2 993.8 L 123.2 98.6 L 121.1 98.6 L 24 182.1 L 24 92.4 L 122.5 6.2 L 201.2 6.2 L 201.2 993.8 Z" },
    { 0.3210, "M 33.5 993.8 L 33.5 935.7 L 134.2 605.7 Q 160.2 515.4 175.6 450.4 Q 191 385.4 197.8 331.6 Q 204.7 277.9 204.7 222.5 L 204.7 137.6 Q 204.7 117 198.8 102.7 Q 193 88.3 182.4 80.4 Q 171.8 72.6 156.7 72.6 Q 141.7 72.6 131.1 80.8 Q 120.5 89 115 104 Q 109.5 119.1 109.5 140.3 L 109.5 327.2 L 31.5 327.2 L 31.5 141.7 Q 31.5 99.9 45.9 67.8 Q 60.2 35.6 88 17.8 Q 115.7 0 156.7 0 Q 197.1 0 225.5 17.5 Q 253.9 34.9 269 66.4 Q 284.1 97.9 284.1 139.6 L 284.1 219 Q 284.1 275.8 275.8 333.3 Q 267.6 390.8 248.5 464.4 Q 229.3 538 198.5 642.7 L 116.0 920.6 L 290.9 920.6 L 290.9 993.8 Z" },
    { 0.3299, "M 165.6 1000 Q 123.2 1000 93.8 982.2 Q 64.3 964.4 49.3 931.2 Q 34.2 898 34.2 853.5 L 34.2 693.4 L 111.6 693.4 L 111.6 856.9 Q 111.6 880.2 118.1 896 Q 124.6 911.7 136.2 919.9 Q 147.8 928.1 165 928.1 Q 181.4 928.1 193.4 919.9 Q 205.3 911.7 211.5 895.6 Q 217.7 879.5 217.7 856.9 L 217.7 594.1 Q 217.7 554.4 200.9 535.6 Q 184.1 516.8 152.6 516.8 L 120.5 516.8 L 120.5 446.3 L 151.3 446.3 Q 169.7 446.3 183.4 438.4 Q 197.1 430.5 204.3 414.1 Q 211.5 397.7 211.5 373.7 L 211.5 137.6 Q 211.5 116.4 205.7 101.6 Q 199.9 86.9 188.9 79.1 Q 178 71.2 163.6 71.2 Q 147.8 71.2 136.9 79.1 Q 125.9 86.9 120.5 101.6 Q 115 116.4 115 137.6 L 115 298.4 L 37.6 298.4 L 37.6 140.3 Q 37.6 98.6 52.4 67.1 Q 67.1 35.6 95.1 17.8 Q 123.2 0 163.6 0 Q 204 0 232.7 17.5 Q 261.5 34.9 276.2 66.4 Q 290.9 97.9 290.9 140.3 L 290.9 352.5 Q 290.9 390.1 282.3 416.8 Q 273.8 443.5 256.7 458.6 Q 239.6 473.6 214.9 477.1 L 214.9 479.8 Q 255.3 483.9 276.9 517.1 Q 298.4 550.3 298.4 610.5 L 298.4 853.5 Q 298.4 898 282 930.9 Q 265.6 963.7 235.8 981.9 Q 206 1000 165.6 1000 Z" },
    { 0.3552, "M 195.8 993.8 L 195.8 794.7 L 28.1 794.7 L 28.1 721.4 Q 37.6 651.6 46.5 587.6 Q 55.4 523.6 65.4 458.9 Q 75.3 394.3 86.6 325.1 Q 97.9 256 111.2 177.6 Q 124.6 99.2 141 6.2 L 272.4 6.2 L 272.4 722.1 L 330.6 722.1 L 330.6 794.7 L 272.4 794.7 L 272.4 993.8 Z M 100.6 722.1 L 195.8 722.1 L 196.4 76.7 L 191.6 76.7 Q 180 147.2 169.4 213.2 Q 158.8 279.3 149.6 342.6 Q 140.3 405.9 132.1 466.1 Q 123.9 526.4 116.4 584.5 Q 108.8 642.7 101.3 700.2 Z" },
    { 0.3320, "M 166.3 1000 Q 125.3 1000 96.2 981.5 Q 67.1 963 52 929.2 Q 37 895.3 37 849.4 L 37 709.1 L 116.4 709.1 L 116.4 856.3 Q 116.4 878.9 122.2 894.9 Q 128 911 139.6 919.2 Q 151.3 927.4 166.3 927.4 Q 182.1 927.4 193.4 919.2 Q 204.7 911 210.8 894.9 Q 217 878.9 217 856.3 L 217 488.7 Q 217 465.4 210.8 450 Q 204.7 434.6 193.7 426.1 Q 182.8 417.5 167.7 417.5 Q 145.1 417.5 131.1 436 Q 117 454.5 117 486.7 Q 117 509.9 117 533.5 Q 117 557.2 117 580.4 L 43.1 580.4 L 53.4 6.2 L 285.4 6.2 L 285.4 80.1 L 124.6 80.1 L 117.7 400.4 L 119.8 400.4 Q 125.3 387.4 135.9 375.8 Q 146.5 364.1 161.9 356.6 Q 177.3 349.1 197.8 349.1 Q 228.6 349.1 250.9 365.2 Q 273.1 381.2 285.1 411.4 Q 297.1 441.5 297.1 484.6 L 297.1 849.4 Q 297.1 896.6 281.3 930.2 Q 265.6 963.7 236.5 981.9 Q 207.4 1000 166.3 1000 Z" },
    { 0.3313, "M 167.7 1000 Q 136.2 1000 111.9 989.4 Q 87.6 978.8 70.5 958.9 Q 53.4 939.1 44.5 911 Q 35.6 883 35.6 847.4 L 35.6 147.8 Q 35.6 102.7 51 69.5 Q 66.4 36.3 95.8 18.1 Q 125.3 0 166.3 0 Q 206 0 234.8 17.8 Q 263.5 35.6 278.9 68.8 Q 294.3 102 294.3 147.2 L 294.3 276.5 L 217 276.5 L 217 140.3 Q 217 119.1 210.8 104 Q 204.7 89 193.7 80.8 Q 182.8 72.6 167 72.6 Q 149.9 72.6 138.6 81.1 Q 127.3 89.7 121.8 105.1 Q 116.4 120.5 116.4 141.7 L 116.4 402.5 L 118.4 402.5 Q 123.9 388.8 134.5 376.5 Q 145.1 364.1 160.8 355.6 Q 176.6 347 198.5 347 Q 228.6 347 251.5 363.1 Q 274.5 379.2 287.1 409 Q 299.8 438.7 299.8 481.2 L 299.8 848 Q 299.8 895.3 284.1 929.2 Q 268.3 963 238.5 981.5 Q 208.8 1000 167.7 1000 Z M 167.7 926.8 Q 182.8 926.8 194.4 918.9 Q 206 911 212.9 895.6 Q 219.7 880.2 219.7 856.9 L 219.7 488.7 Q 219.7 466.1 212.9 451.1 Q 206 436 194.7 428.1 Q 183.4 420.3 168.4 420.3 Q 152 420.3 140.3 428.8 Q 128.7 437.4 122.5 452.8 Q 116.4 468.2 116.4 488.7 L 116.4 856.3 Q 116.4 879.5 123.2 895.3 Q 130 911 141.7 918.9 Q 153.3 926.8 167.7 926.8 Z" },
    { 0.2971, "M 55.4 993.8 L 197.1 81.5 L 197.1 79.4 L 21.9 79.4 L 21.9 6.2 L 273.1 6.2 L 273.1 83.5 L 133.5 993.8 Z" },
    { 0.3388, "M 169.7 1000 Q 125.9 1000 95.5 981.5 Q 65 963 49.3 929.5 Q 33.5 896 33.5 850.8 L 33.5 605.7 Q 33.5 568.8 42.1 541.4 Q 50.7 514 68.1 496.6 Q 85.6 479.1 110.9 470.9 L 110.9 468.9 Q 78 457.9 59.2 426.8 Q 40.4 395.6 40.4 339.5 L 40.4 144.4 Q 40.4 100.6 55.4 68.1 Q 70.5 35.6 99.2 17.8 Q 128 0 169.7 0 Q 210.8 0 239.6 17.8 Q 268.3 35.6 283.4 67.8 Q 298.4 99.9 298.4 144.4 L 298.4 339.5 Q 298.4 395.6 279.6 426.8 Q 260.8 457.9 227.2 468.9 L 227.2 470.9 Q 253.3 479.1 270.7 496.6 Q 288.2 514 297.1 541.4 Q 306 568.8 306 605.7 L 306 850.8 Q 306 896.6 289.9 930.2 Q 273.8 963.7 243.3 981.9 Q 212.9 1000 169.7 1000 Z M 169.7 928.1 Q 186.9 928.1 199.5 919.6 Q 212.2 911 218.7 895.6 Q 225.2 880.2 225.2 858.3 L 225.2 577.7 Q 225.2 555.8 218.7 540.7 Q 212.2 525.7 199.9 517.1 Q 187.5 508.6 169.7 508.6 Q 152 508.6 139.6 517.1 Q 127.3 525.7 120.8 540.7 Q 114.3 555.8 114.3 577.7 L 114.3 858.3 Q 114.3 880.2 120.8 895.6 Q 127.3 911 139.6 919.6 Q 152 928.1 169.7 928.1 Z M 169.7 439.4 Q 185.5 439.4 196.4 432.2 Q 207.4 425.1 213.2 410.3 Q 219 395.6 219 373.7 L 219 136.2 Q 219 115.7 213.2 101 Q 207.4 86.2 196.4 78.7 Q 185.5 71.2 169.7 71.2 Q 154 71.2 143.1 78.7 Q 132.1 86.2 126.3 100.6 Q 120.5 115 120.5 136.2 L 120.5 373.7 Q 120.5 394.9 125.9 409.7 Q 131.4 424.4 142.7 431.9 Q 154 439.4 169.7 439.4 Z" },
    { 0.3313, "M 162.9 0 Q 194.4 0 219 10.6 Q 243.7 21.2 260.8 41.1 Q 277.9 60.9 286.4 89 Q 295 117 295 152.6 L 295 852.2 Q 295 897.3 279.6 930.5 Q 264.2 963.7 234.8 981.9 Q 205.3 1000 164.3 1000 Q 124.6 1000 95.8 982.2 Q 67.1 964.4 52 931.2 Q 37 898 37 852.8 L 37 723.5 L 113.6 723.5 L 113.6 859.7 Q 113.6 880.9 119.8 896 Q 125.9 911 137.2 919.2 Q 148.5 927.4 164.3 927.4 Q 180.7 927.4 192 918.9 Q 203.3 910.3 208.8 894.9 Q 214.2 879.5 214.2 858.3 L 214.2 597.5 L 212.2 597.5 Q 207.4 611.2 196.8 623.5 Q 186.2 635.9 170.1 644.4 Q 154 653 132.8 653 Q 102 653 79.4 636.9 Q 56.8 620.8 44.1 591 Q 31.5 561.3 31.5 518.8 L 31.5 152 Q 31.5 104.7 47.2 70.8 Q 63 37 92.7 18.5 Q 122.5 0 162.9 0 Z M 162.9 73.2 Q 147.8 73.2 136.2 81.1 Q 124.6 89 118.1 104.4 Q 111.6 119.8 111.6 143.1 L 111.6 511.3 Q 111.6 533.9 118.1 548.9 Q 124.6 564 135.9 571.9 Q 147.2 579.7 162.2 579.7 Q 179.3 579.7 190.6 571.2 Q 201.9 562.6 208.1 547.2 Q 214.2 531.8 214.2 511.3 L 214.2 143.7 Q 214.2 120.5 207.7 104.7 Q 201.2 89 189.6 81.1 Q 178 73.2 162.9 73.2 Z" },
    { 0.1848, "M 92.4 374.0 Q 69.8 374.0 54.4 358.3 Q 39.0 342.6 39.0 320.0 Q 39.0 296.8 54.4 281.4 Q 69.8 266.0 92.4 266.0 Q 115.0 266.0 130.0 281.4 Q 145.1 296.8 145.1 320.0 Q 145.1 342.6 130.0 358.3 Q 115.0 374.0 92.4 374.0 Z M 92.4 734.0 Q 69.8 734.0 54.4 718.3 Q 39.0 702.6 39.0 680.0 Q 39.0 656.8 54.4 641.4 Q 69.8 626.0 92.4 626.0 Q 115.0 626.0 130.0 641.4 Q 145.1 656.8 145.1 680.0 Q 145.1 702.6 130.0 718.3 Q 115.0 734.0 92.4 734.0 Z" },
};

static constexpr VectorGlyphData kRailsGlyphs[11] = {
    { 0.8184, "M 363.3 970.7 L 363.3 1000 L 367.3 1000 Q 546.9 1000 649.4 873.6 Q 751.8 748.5 751.8 501 Q 751.8 253.5 649.4 128.4 Q 546.9 2.7 367.3 2.7 L 363.3 2.7 L 363.3 31.9 L 367.3 31.9 Q 526.9 31.9 621.4 152.4 Q 715.9 272.8 715.9 501 Q 715.9 729.2 621.4 849.6 Q 526.3 970.7 367.3 970.7 Z M 586.8 822.4 Q 668.7 713.9 668.7 501 Q 668.7 288.1 586.8 179.6 Q 505 71.2 367.3 71.2 Q 228.9 71.2 148.4 179.6 Q 66.5 288.1 66.5 501 Q 66.5 713.9 148.4 822.4 Q 229.5 931.5 367.3 931.5 Q 505 931.5 586.8 822.4 Z M 367.3 898.2 Q 246.2 898.2 175 796.4 Q 103.1 695.3 103.1 501 Q 103.1 306.7 175 205.6 Q 246.2 104.5 367.3 104.5 Q 489 104.5 560.9 205.6 Q 632.1 306.7 632.1 501 Q 632.1 695.3 560.9 796.4 Q 489 898.2 367.3 898.2 Z M 371.3 858.9 L 371.3 829.7 L 367.3 829.7 Q 284.8 829.7 236.2 745.2 Q 187 660.7 187 501 Q 187 341.3 236.2 256.8 Q 284.8 173 367.3 173 L 371.3 173 L 371.3 143.7 L 367.3 143.7 Q 268.1 143.7 209.6 232.2 Q 150.4 321.4 150.4 501 Q 150.4 680.6 209.6 769.8 Q 268.8 858.9 367.3 858.9 Z" },
    { 0.4923, "M 277.4 981.4 L 312 981.4 L 312 21.3 L 277.4 21.3 Z M 395.9 21.3 L 361.3 21.3 L 361.3 981.4 L 395.9 981.4 Z M 232.2 103.1 L 232.2 64.5 L 19.3 200.3 L 19.3 238.9 Z M 232.2 154.4 L 19.3 290.1 L 19.3 328.7 L 232.2 192.9 Z" },
    { 0.7432, "M 81.2 875.6 L 81.2 908.2 L 692.6 908.2 L 692.6 875.6 L 127.1 875.6 L 435.8 548.9 Q 517 462.4 546.9 401.9 Q 577.5 340 577.5 274.8 Q 577.5 214.9 546.2 167.7 Q 514.3 121.8 457.8 95.1 Q 401.2 69.2 327.3 69.2 Q 252.8 69.2 194.9 99.1 Q 137.1 129.1 104.5 181.6 Q 71.2 234.9 71.2 302.1 L 71.2 310 L 107.1 310 L 107.1 302.1 Q 107.1 243.5 135.7 198.9 Q 165 153 214.2 127.7 Q 263.5 101.8 327.3 101.8 Q 423.2 101.8 481.7 149.7 Q 540.9 198.9 540.9 274.8 Q 540.9 332 513.6 389.9 Q 487 446.4 412.5 525 Z M 81.8 948.1 L 81.8 981.4 L 692.6 981.4 L 692.6 948.1 Z M 155 301.4 L 155 310 L 191 310 L 191 301.4 Q 191 246.8 231.5 208.9 Q 271.5 171 327.3 171 L 331.3 171 L 331.3 141.7 L 327.3 141.7 Q 252.8 141.7 204.3 186.3 Q 155 231.5 155 301.4 Z M 477.7 568.9 L 221.6 838.3 L 266.1 838.3 L 504.3 592.8 Q 566.2 528.9 599.5 479 Q 633.4 428.5 647.4 378.6 Q 661.3 329.3 661.3 274.8 Q 661.3 192.9 620.1 130.4 Q 579.5 69.9 503.7 34.6 Q 429.8 0 327.3 0 L 322.7 0 L 322.7 29.3 L 327.3 29.3 Q 415.2 29.3 483 60.5 Q 548.9 91.8 587.5 147.7 Q 624.8 204.3 624.8 274.8 Q 624.8 324 611.4 369.9 Q 598.8 413.8 566.2 461.7 Q 532.9 511.6 477.7 568.9 Z" },
    { 0.7731, "M 348.6 970.7 L 348.6 1000 L 352.6 1000 Q 462.4 1000 542.2 963.4 Q 624.1 926.8 668.7 861.6 Q 713.2 797.1 713.2 709.2 Q 713.2 610.1 663.3 544.9 Q 612.1 479.7 523 461.7 L 523.6 487 Q 600.1 459.7 640.1 401.9 Q 681.3 343.3 681.3 266.1 Q 681.3 145.7 590.2 73.9 Q 499 2.7 345.3 2.7 L 341.3 2.7 L 341.3 31.9 L 345.3 31.9 Q 433.8 31.9 501.7 61.2 Q 568.2 89.8 605.5 143 Q 642.7 196.3 642.7 266.1 Q 642.7 341.3 602.1 395.9 Q 561.5 450.4 488.4 471.7 L 488.4 482.4 Q 569.5 493 622.8 556.2 Q 674.7 620.1 674.7 709.2 Q 674.7 785.1 633.4 844.3 Q 591.5 904.2 519.6 936.8 Q 447.1 970.7 352.6 970.7 Z M 79.8 282.1 L 116.4 282.1 Q 119.1 200.9 182.3 151.7 Q 244.8 103.1 345.3 103.1 Q 437.1 103.1 493.7 147.7 Q 550.9 192.9 550.9 266.1 Q 550.9 338 497.7 381.9 Q 445.1 426.5 358 426.5 L 285.4 426.5 L 285.4 459.1 L 358 459.1 Q 463.7 459.1 526.3 406.5 Q 588.8 354.6 588.8 266.1 Q 588.8 179.6 521.6 124.4 Q 454.4 69.9 345.3 69.9 Q 268.1 69.9 210.2 96.5 Q 151.7 123.1 117.1 171 Q 83.2 217.6 79.8 282.1 Z M 163 282.1 L 198.9 282.1 Q 201.6 235.5 244.8 203.6 Q 286.8 171.7 345.3 171.7 L 350 171.7 L 350 142.4 L 345.3 142.4 Q 267.5 142.4 217.6 180.3 Q 167 218.9 163 282.1 Z M 179 709.2 L 143 709.2 Q 147.7 777.1 204.9 818.4 Q 261.5 858.9 352.6 858.9 L 356.6 858.9 L 356.6 829.7 L 352.6 829.7 Q 280.1 829.7 232.2 795.7 Q 184.3 763.1 179 709.2 Z M 95.8 709.2 L 59.9 709.2 Q 62.5 811 143 870.9 Q 221.6 931.5 352.6 931.5 Q 433.1 931.5 493 902.9 Q 553.6 874.9 587.5 825 Q 620.8 774.5 620.8 709.2 Q 620.8 611.4 550.9 556.9 Q 481.7 502.3 358 502.3 L 285.4 502.3 L 285.4 534.9 L 358 534.9 Q 463.7 534.9 523 581.5 Q 582.8 628.7 582.8 709.2 Q 582.8 793.7 519 845.6 Q 455.8 898.2 352.6 898.2 Q 238.2 898.2 169 847 Q 99.8 795.7 95.8 709.2 Z" },
    { 0.7725, "M 33.3 684 L 33.3 716.6 L 473.1 716.6 L 473.1 684 L 72.5 684 Q 143 564.9 240.2 415.8 Q 340 264.1 459.7 89.2 L 459.7 24 Q 406.5 100.5 314.7 239.5 Q 256.8 327.3 168.3 466.4 Q 107.8 560.9 33.3 684 Z M 155 649.4 L 191.6 649.4 Q 211.6 614.1 232.2 580.2 Q 247.5 554.9 295.4 478.4 Q 342 405.2 365.3 369.3 Q 423.8 280.8 426.5 276.8 Q 453.8 236.2 462.4 225.5 L 462.4 167.7 Q 395.9 263.5 341.3 347.3 Q 282.1 438.5 233.5 517 Q 192.9 582.8 155 649.4 Z M 33.3 765.8 L 33.3 798.4 L 473.1 798.4 L 473.1 765.8 Z M 507.7 21.3 L 507.7 981.4 L 542.2 981.4 L 542.2 21.3 Z M 591.5 21.3 L 591.5 716.6 L 745.8 716.6 L 745.8 684 L 626.1 684 L 626.1 21.3 Z M 591.5 765.8 L 591.5 981.4 L 626.1 981.4 L 626.1 798.4 L 745.8 798.4 L 745.8 765.8 Z" },
    { 0.7678, "M 497.7 897.5 Q 558.9 864.3 594.1 805.1 Q 628.7 746.5 628.7 670 Q 628.7 593.5 596.1 534.9 Q 563.5 477 505.7 442.4 Q 447.1 409.2 373.3 409.2 Q 321.4 409.2 275.4 430.5 Q 230.2 452.4 204.3 490.4 L 246.2 53.9 L 664.7 53.9 L 664.7 21.3 L 212.2 21.3 L 161 560.2 L 192.3 560.2 Q 248.2 445.1 373.3 445.1 Q 438.5 445.1 487 473.7 Q 536.3 503 564.9 552.9 Q 592.8 604.1 592.8 670 Q 592.8 736.5 562.9 787.8 Q 531.6 840.3 479 868.9 Q 425.8 898.2 356.6 898.2 Q 254.2 898.2 187.6 846.3 Q 119.8 793.7 113.1 709.9 L 76.5 709.9 Q 79.2 774.5 117.1 825 Q 154.4 874.9 215.6 902.9 Q 276.8 931.5 356.6 931.5 Q 436.5 931.5 497.7 897.5 Z M 358 858.9 L 361.9 858.9 L 361.9 829.7 L 358 829.7 Q 292.1 829.7 247.5 796.4 Q 202.9 763.8 196.9 709.9 L 160.3 709.9 Q 165 776.4 219.6 817.7 Q 274.1 858.9 358 858.9 Z M 129.7 21.3 L 78.5 560.2 L 114.4 560.2 L 165.7 21.3 Z M 352 970.7 L 352 1000 L 356.6 1000 Q 464.4 1000 545.6 958.1 Q 626.1 917.5 671.3 841.7 Q 715.9 767.1 715.9 666 Q 715.9 564.9 674.7 489.7 Q 632.7 416.5 556.9 375.2 Q 481 335.3 376.6 335.3 L 366.6 335.3 Q 359.9 335.3 356.6 336 L 356.6 364.6 L 372.6 364.6 Q 467.1 364.6 535.6 401.2 Q 604.8 438.5 642.7 506.3 Q 680 574.9 680 666 Q 680 755.8 639.4 824.4 Q 598.8 893.5 525.6 932.1 Q 453.1 970.7 356.6 970.7 Z M 285.4 93.8 L 282.8 126.4 L 664.7 126.4 L 664.7 93.8 Z" },
    { 0.7898, "M 368.6 926.8 Q 450.4 926.8 513 894.2 Q 574.9 862.9 611.4 805.1 Q 646.7 747.8 646.7 674 Q 646.7 594.8 611.4 533.6 Q 576.2 473.7 513 438.5 Q 450.4 403.9 368.6 403.9 Q 294.1 403.9 232.9 439.1 Q 171 475.7 136.4 536.3 Q 100.5 596.8 100.5 674 Q 100.5 745.8 136.4 802.4 Q 171 860.3 232.9 893.5 Q 294.1 926.8 368.6 926.8 Z M 369.3 854.3 L 373.9 854.3 L 373.9 825.7 L 369.3 825.7 Q 300.1 825.7 256.8 783.1 Q 212.2 740.5 212.2 676.6 Q 212.2 602.8 256.8 554.2 Q 300.7 505.7 369.3 505.7 L 373.9 505.7 L 373.9 476.4 L 369.3 476.4 Q 312 476.4 269.5 503 Q 226.2 529.6 200.9 574.9 Q 176.3 619.4 176.3 676.6 Q 176.3 751.2 230.2 802.4 Q 284.1 854.3 369.3 854.3 Z M 368.6 894.2 Q 303.4 894.2 250.2 864.9 Q 198.3 836.3 167 786.4 Q 136.4 737.2 136.4 674 Q 136.4 605.5 167 552.2 Q 198.9 497.7 250.2 467.7 Q 302.7 437.1 368.6 437.1 Q 439.1 437.1 494.3 467.1 Q 548.9 497 580.2 550.2 Q 610.8 603.5 610.8 674 Q 610.8 739.2 580.2 788.4 Q 549.6 838.3 494.3 866.3 Q 439.1 894.2 368.6 894.2 Z M 364.6 966.7 L 364.6 996 L 368.6 996 Q 477.7 996 558.9 956.1 Q 640.7 915.5 685.3 843.6 Q 729.9 771.1 729.9 674 Q 729.9 570.9 685.3 495.7 Q 640.7 421.2 558.9 377.2 Q 478.4 335.3 368.6 335.3 L 364.6 335.3 L 364.6 364.6 L 368.6 364.6 Q 464.4 364.6 537.6 403.9 Q 610.8 443.1 652 512.3 Q 693.3 582.8 693.3 674 Q 693.3 759.8 652 826.3 Q 611.4 892.2 537.6 929.5 Q 464.4 966.7 368.6 966.7 Z M 135.1 471.7 L 164.3 443.8 Q 169.7 364.6 195.6 305.4 Q 221.6 244.2 266.1 209.6 Q 310.7 174.3 368.6 174.3 L 373.3 174.3 L 373.3 145 L 368.6 145 Q 297.4 145 246.2 187.6 Q 194.3 230.2 165.7 304.1 Q 137.1 377.2 135.1 471.7 Z M 66.5 517.6 L 66.5 583.5 L 92.5 528.9 Q 95.1 331.3 169 217.6 Q 242.2 105.8 368.6 105.8 Q 421.8 105.8 469.7 125.1 Q 515 145 546.2 179 Q 576.8 214.2 581.5 256.8 L 617.4 256.8 Q 611.4 206.3 576.2 163.7 Q 540.3 121.8 486.4 97.1 Q 432.5 72.5 368.6 72.5 Q 276.1 72.5 208.3 126.4 Q 140.4 181 103.8 280.8 Q 66.5 381.2 66.5 517.6 Z M 665.3 256.8 L 701.3 256.8 Q 695.9 182.3 651.4 125.7 Q 607.5 69.9 533.6 36.6 Q 461.7 4 368.6 4 L 364.6 4 L 364.6 33.3 L 368.6 33.3 Q 447.1 33.3 513.6 62.5 Q 579.5 91.8 620.1 142.4 Q 660 192.3 665.3 256.8 Z" },
    { 0.6873, "M 610.1 53.9 L 137.7 981.4 L 179 981.4 L 644 53.9 L 644 21.3 L 43.2 21.3 L 43.2 53.9 Z M 644 151.7 L 230.9 981.4 L 271.5 981.4 L 644 223.6 Z M 43.2 97.8 L 43.2 130.4 L 519.6 130.4 L 536.9 97.8 Z" },
    { 0.7804, "M 337.3 970.7 L 337.3 1000 L 342 1000 Q 452.4 1000 536.3 964.1 Q 620.8 927.5 667.3 863.6 Q 713.9 799.1 713.9 714.6 Q 713.9 636.1 664.7 566.9 Q 614.8 497.7 520.3 477 L 521 493 Q 599.5 464.4 640.7 401.9 Q 682 340.7 682 274.1 Q 682 191.6 639.4 131.1 Q 596.1 69.2 520.3 35.9 Q 443.8 2 342 2 L 337.3 2 L 337.3 24 L 342 24 Q 431.1 24 499 56.6 Q 568.2 89.8 606.8 145 Q 646 202.3 646 274.1 Q 646 348 601.5 403.2 Q 556.9 459.1 488.4 475.7 L 488.4 495.7 Q 541.6 503.7 583.5 534.3 Q 626.1 564.9 652 612.1 Q 678 659.3 678 714.6 Q 678 787.8 634.7 846.3 Q 590.2 904.9 515 937.5 Q 438.5 970.7 342 970.7 Z M 563.5 164.3 Q 530.9 117.8 473.7 90.5 Q 417.8 63.9 342 63.9 Q 265.5 63.9 209.6 90.5 Q 152.4 117.1 119.1 164.3 Q 86.5 210.9 86.5 274.1 Q 86.5 336 119.1 382.6 Q 152.4 429.8 209.6 456.4 Q 265.5 483 342 483 Q 417.8 483 473.7 456.4 Q 530.9 429.1 563.5 382.6 Q 595.5 336 595.5 274.1 Q 595.5 212.2 563.5 164.3 Z M 123.1 274.1 Q 123.1 196.3 184.3 147 Q 245.5 97.8 342 97.8 Q 405.9 97.8 455.1 120.4 Q 503.7 143 532.9 183.6 Q 560.9 223.6 560.9 274.1 Q 560.9 354 500.3 403.9 Q 439.1 453.8 342 453.8 Q 244.8 453.8 183.6 403.9 Q 123.1 355.3 123.1 274.1 Z M 209.6 274.1 Q 209.6 228.2 247.5 197.6 Q 284.1 167 342 167 L 346 167 L 346 137.7 L 342 137.7 Q 267.5 137.7 220.2 175.6 Q 173 213.6 173 274.1 Q 173 336 220.2 375.2 Q 267.5 414.5 342 414.5 L 346 414.5 L 346 385.2 L 342 385.2 Q 284.8 385.2 247.5 353.3 Q 209.6 322.7 209.6 274.1 Z M 627.4 709.2 Q 627.4 611.4 553.6 558.2 Q 480.4 505.7 342 505.7 Q 213.6 505.7 140.4 560.9 Q 66.5 616.8 66.5 713.9 Q 66.5 813.7 141.1 872.3 Q 216.2 931.5 342 931.5 Q 425.8 931.5 489.7 902.9 Q 554.2 874.3 590.8 823.7 Q 627.4 774.5 627.4 709.2 Z M 102.5 713.9 Q 102.5 632.7 168.3 583.5 Q 232.9 534.9 342 534.9 Q 459.1 534.9 525.6 581.5 Q 591.5 628.7 591.5 709.2 Q 591.5 763.1 559.5 806.4 Q 526.3 850.3 471.1 873.6 Q 415.2 898.2 342 898.2 Q 232.9 898.2 168.3 847.6 Q 102.5 797.7 102.5 713.9 Z M 231.5 635.4 Q 274.8 604.1 342 604.1 L 346 604.1 L 346 574.9 L 342 574.9 Q 254.2 574.9 203.6 612.8 Q 153 650.7 153 715.9 Q 153 781.8 203.6 820.4 Q 254.2 858.9 342 858.9 L 346 858.9 L 346 829.7 L 342 829.7 Q 274.1 829.7 231.5 797.7 Q 189 765.8 189 715.9 Q 189 666 231.5 635.4 Z" },
    { 0.7898, "M 324.7 930.1 Q 471.1 930.1 553.6 810.4 Q 635.4 691.3 635.4 478.4 Q 635.4 368.6 600.8 276.8 Q 566.2 184.3 498.3 127.7 Q 429.8 71.9 328 71.9 Q 252.8 71.9 192.3 105.8 Q 130.4 140.4 95.8 197.6 Q 59.9 255.5 59.9 328 Q 59.9 405.2 95.8 465.7 Q 130.4 526.9 192.3 563.5 Q 252.8 599.5 328 599.5 Q 395.2 599.5 450.4 575.5 Q 505.7 552.2 543.6 507.7 Q 581.5 462.4 595.5 399.9 Q 599.5 438.5 599.5 478.4 Q 599.5 678 527.6 787.8 Q 455.8 897.5 324.7 897.5 Q 227.5 897.5 170.3 855 Q 111.1 813 100.5 734.5 L 64.5 734.5 Q 74.5 827 143.7 878.2 Q 212.9 930.1 324.7 930.1 Z M 324.7 858.3 L 328.7 858.3 L 328.7 828.3 L 324.7 828.3 Q 272.8 828.3 232.2 800.4 Q 191.6 773.8 184.3 734.5 L 148.4 734.5 Q 154.4 787.1 205.6 822.4 Q 256.8 858.3 324.7 858.3 Z M 324.7 635.4 L 324.7 664.7 L 334.7 664.7 Q 409.2 664.7 473.1 636.1 Q 538.9 606.8 564.2 563.5 L 568.2 526.3 Q 534.9 580.2 473.1 607.5 Q 409.8 635.4 324.7 635.4 Z M 328.7 526.9 L 332.7 526.9 L 332.7 497.7 L 328.7 497.7 Q 262.1 497.7 216.9 447.8 Q 171 398.5 171 326 Q 171 261.5 216.9 217.6 Q 262.1 173.7 328.7 173.7 L 332.7 173.7 L 332.7 144.4 L 328.7 144.4 Q 244.8 144.4 190.3 195.6 Q 135.7 246.2 135.7 326 Q 135.7 383.9 161 429.1 Q 186.3 475 229.5 501 Q 273.5 526.9 328.7 526.9 Z M 328 566.2 Q 262.8 566.2 209.6 534.9 Q 157.7 504.3 126.4 449.1 Q 95.8 395.9 95.8 328 Q 95.8 264.8 126.4 214.2 Q 157.7 163 209.6 134.4 Q 262.8 105.1 328 105.1 Q 395.9 105.1 451.1 136.4 Q 504.3 167.7 538.3 221.6 Q 570.2 275.4 570.2 342 Q 570.2 405.2 538.9 456.4 Q 506.3 508.3 452.4 536.9 Q 397.2 566.2 328 566.2 Z M 320.7 970.1 L 320.7 999.3 L 324.7 999.3 Q 514.3 999.3 618.8 862.9 Q 723.2 727.9 723.2 478.4 Q 723.2 252.2 619.4 127.7 Q 515.6 3.3 328 3.3 L 324 3.3 L 324 32.6 L 328 32.6 Q 437.8 32.6 518.3 87.2 Q 598.1 141.7 643.4 241.5 Q 687.3 342 687.3 478.4 Q 687.3 632.1 644 742.5 Q 600.8 852.3 519 911.5 Q 438.5 970.1 324.7 970.1 Z" },
    { 0.3200, "M 123.8 366.6 L 123.8 391.9 Q 178.3 391.9 216.2 356 Q 253.5 320 253.5 268.8 Q 253.5 217.6 216.2 181.6 Q 178.3 145.7 123.8 145.7 L 123.8 171 Q 167.7 172.3 194.9 199.6 Q 222.9 228.2 222.9 268.8 Q 222.9 309.4 194.9 337.3 Q 166.3 365.3 123.8 366.6 Z M 79.2 713.2 Q 59.9 732.5 59.9 758.5 Q 59.9 784.4 79.2 803.7 Q 97.8 822.4 123.8 822.4 Q 149.7 822.4 168.3 803.7 Q 187 785.1 187 758.5 Q 187 731.9 168.3 713.2 Q 149.7 694.6 123.8 694.6 Q 97.8 694.6 79.2 713.2 Z M 99.1 782.4 Q 89.2 771.1 89.2 758.5 Q 89.2 745.8 99.1 734.5 Q 109.1 723.9 123.8 723.9 Q 138.4 723.9 148.4 734.5 Q 157.7 745.8 157.7 758.5 Q 157.7 771.1 148.4 782.4 Q 138.4 793.1 123.8 793.1 Q 109.1 793.1 99.1 782.4 Z M 123.8 856.3 L 123.8 881.6 Q 178.3 881.6 216.2 845.6 Q 253.5 809.7 253.5 758.5 Q 253.5 707.3 216.2 671.3 Q 178.3 635.4 123.8 635.4 L 123.8 660.7 Q 167.7 662 194.9 689.3 Q 222.9 718.6 222.9 758.5 Q 222.9 799.1 194.9 827 Q 166.3 855 123.8 856.3 Z M 79.2 223.6 Q 59.9 242.8 59.9 268.8 Q 59.9 294.7 79.2 314 Q 97.8 332.7 123.8 332.7 Q 149.7 332.7 168.3 314 Q 187 295.4 187 268.8 Q 187 242.2 168.3 223.6 Q 149.7 204.9 123.8 204.9 Q 97.8 204.9 79.2 223.6 Z M 99.1 292.7 Q 89.2 281.4 89.2 268.8 Q 89.2 256.2 99.1 244.8 Q 109.1 234.2 123.8 234.2 Q 138.4 234.2 148.4 244.8 Q 157.7 256.2 157.7 268.8 Q 157.7 281.4 148.4 292.7 Q 138.4 303.4 123.8 303.4 Q 109.1 303.4 99.1 292.7 Z" },
};


inline int VectorGlyphIndex(wchar_t ch) {
    if (ch >= L'0' && ch <= L'9') return (int)(ch - L'0');
    if (ch == L':') return 10;
    return 0;
}

inline const VectorGlyphData& GetVectorGlyph(const std::wstring& style, wchar_t ch) {
    int idx = VectorGlyphIndex(ch);
    if (style == L"glassTower") return kTallGlyphs[idx];
    if (style == L"glassPinstripe") return kRailsGlyphs[idx];
    return kStencilGlyphs[idx];
}

inline double GetVectorTabularAdvanceRatio(const std::wstring& style) {
    const VectorGlyphData* tbl = (style == L"glassTower") ? kTallGlyphs
                            : (style == L"glassPinstripe") ? kRailsGlyphs
                                                       : kStencilGlyphs;
    double maxAdv = 0.0;
    for (int i = 0; i < 10; ++i) {
        if (tbl[i].advanceRatio > maxAdv) maxAdv = tbl[i].advanceRatio;
    }
    return maxAdv;
}

inline void GetTallWeightOffset(double stretchRatio, double& outOx, double& outOy) {
    const auto& fw = g_settings.clearline.fontWeight;
    double ox = 0.0;
    if (fw == L"thin") ox = -11.0;
    else if (fw == L"light") ox = -5.0;
    else if (fw == L"semibold") ox = 7.0;
    else if (fw == L"bold") ox = 13.0;
    else ox = 0.0;

    double oy = ((36.3 + ox) / stretchRatio) - 36.3;
    oy = std::clamp(oy, -19.0, 19.0);
    outOx = ox;
    outOy = oy;
}

struct ParsedGlyphSeg {
    bool isQuad = false;
    double x1 = 0.0, y1 = 0.0;
    double x2 = 0.0, y2 = 0.0;
};

struct ParsedGlyphContour {
    double startX = 0.0, startY = 0.0;
    std::vector<ParsedGlyphSeg> segs;
};

inline std::pair<double, double> OutwardUnitNormal(double dx, double dy) {
    double len = std::hypot(dx, dy);
    if (len < 1e-6) return { 0.0, 0.0 };
    return { dy / len, -dx / len };
}

inline std::pair<double, double> MiterOffset(
    std::pair<double, double> n1,
    std::pair<double, double> n2,
    double ox,
    double oy)
{
    double mx = n1.first + n2.first;
    double my = n1.second + n2.second;
    double mlen = std::hypot(mx, my);
    if (mlen < 1e-4) return { n1.first * ox, n1.second * oy };
    double dot = n1.first * n2.first + n1.second * n2.second;
    double denom = std::max(0.65, 1.0 + dot);
    double sx = mx / denom;
    double sy = my / denom;
    double slen = std::hypot(sx, sy);
    double maxMiter = (dot < -0.45) ? 1.08 : 1.42;
    if (slen > maxMiter) {
        sx = (sx / slen) * maxMiter;
        sy = (sy / slen) * maxMiter;
    }
    return { sx * ox, sy * oy };
}

wuxm::PathGeometry BuildVectorPathGeometry(
    const char* d,
    double scaleX,
    double scaleY,
    double padX,
    double padY,
    double offsetX = 0.0,
    double offsetY = 0.0,
    bool isTallColon = false)
{
    wuxm::PathGeometry geom;
    geom.FillRule(wuxm::FillRule::Nonzero);

    bool hasOffset = (std::abs(offsetX) > 1e-5 || std::abs(offsetY) > 1e-5);
    const char* p = d;

    std::vector<ParsedGlyphContour> contours;
    ParsedGlyphContour current;
    bool inContour = false;

    auto finishContour = [&]() {
        if (!inContour || current.segs.empty()) {
            current = ParsedGlyphContour{};
            inContour = false;
            return;
        }
        const auto& last = current.segs.back();
        if (std::hypot(last.x2 - current.startX, last.y2 - current.startY) > 0.01) {
            current.segs.push_back({ false, 0.0, 0.0, current.startX, current.startY });
        }
        contours.push_back(std::move(current));
        current = ParsedGlyphContour{};
        inContour = false;
    };

    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',') ++p;
        if (!*p) break;
        char cmd = *p++;
        if (cmd == 'M') {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            finishContour();
            current.startX = x;
            current.startY = y;
            inContour = true;
        } else if (cmd == 'L' && inContour) {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            current.segs.push_back({ false, 0.0, 0.0, x, y });
        } else if (cmd == 'Q' && inContour) {
            double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0;
            if (!ParseAsciiDouble(p, x1) || !ParseAsciiDouble(p, y1) ||
                !ParseAsciiDouble(p, x2) || !ParseAsciiDouble(p, y2)) break;
            current.segs.push_back({ true, x1, y1, x2, y2 });
        } else if (cmd == 'Z' && inContour) {
            finishContour();
        }
    }
    finishContour();

    for (const auto& c : contours) {
        size_t n = c.segs.size();
        if (n == 0) continue;

        double cyAnchor = (isTallColon && c.startY < 500.0) ? 320.0 : 680.0;
        auto MapPt = [&](double x, double y) -> winrt::Windows::Foundation::Point {
            if (isTallColon) {
                return Pt(padX + x * scaleX, padY + cyAnchor * scaleY + (y - cyAnchor) * scaleX);
            }
            return Pt(padX + x * scaleX, padY + y * scaleY);
        };

        if (!hasOffset) {
            wuxm::PathFigure fig;
            fig.IsFilled(true);
            fig.IsClosed(true);
            fig.StartPoint(MapPt(c.startX, c.startY));
            for (const auto& s : c.segs) {
                if (!s.isQuad) {
                    wuxm::LineSegment seg;
                    seg.Point(MapPt(s.x2, s.y2));
                    fig.Segments().Append(seg);
                } else {
                    wuxm::QuadraticBezierSegment seg;
                    seg.Point1(MapPt(s.x1, s.y1));
                    seg.Point2(MapPt(s.x2, s.y2));
                    fig.Segments().Append(seg);
                }
            }
            geom.Figures().Append(fig);
            continue;
        }

        double ox = isTallColon ? (offsetX * 0.65) : offsetX;
        double oy = isTallColon ? (offsetX * 0.65) : offsetY;

        std::vector<std::pair<double, double>> pts;
        pts.reserve(n + 1);
        pts.emplace_back(c.startX, c.startY);

        std::vector<std::pair<double, double>> startNorms;
        std::vector<std::pair<double, double>> endNorms;
        startNorms.reserve(n);
        endNorms.reserve(n);

        double px = c.startX, py = c.startY;
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            if (!s.isQuad) {
                auto nv = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                startNorms.push_back(nv);
                endNorms.push_back(nv);
                px = s.x2;
                py = s.y2;
            } else {
                auto nv1 = OutwardUnitNormal(s.x1 - px, s.y1 - py);
                auto nv2 = OutwardUnitNormal(s.x2 - s.x1, s.y2 - s.y1);
                if (nv1.first * nv1.first + nv1.second * nv1.second < 1e-6) {
                    nv1 = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                }
                if (nv2.first * nv2.first + nv2.second * nv2.second < 1e-6) {
                    nv2 = nv1;
                }
                startNorms.push_back(nv1);
                endNorms.push_back(nv2);
                px = s.x2;
                py = s.y2;
            }
            pts.emplace_back(px, py);
        }

        std::vector<std::pair<double, double>> offPts;
        offPts.reserve(n + 1);
        for (size_t i = 0; i <= n; ++i) {
            size_t prevIdx = (i == 0) ? (n - 1) : (i - 1);
            size_t nextIdx = (i == n) ? 0 : i;
            auto sh = MiterOffset(endNorms[prevIdx], startNorms[nextIdx], ox, oy);
            offPts.emplace_back(pts[i].first + sh.first, pts[i].second + sh.second);
        }

        struct OffsetSeg {
            bool isQuad = false;
            double x0 = 0.0, y0 = 0.0;
            double x1 = 0.0, y1 = 0.0;
            double x2 = 0.0, y2 = 0.0;
        };

        std::vector<OffsetSeg> osegs;
        osegs.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            OffsetSeg os;
            os.isQuad = s.isQuad;
            os.x0 = offPts[i].first;
            os.y0 = offPts[i].second;
            os.x2 = offPts[i + 1].first;
            os.y2 = offPts[i + 1].second;
            if (s.isQuad) {
                auto shQ = MiterOffset(startNorms[i], endNorms[i], ox, oy);
                os.x1 = s.x1 + shQ.first;
                os.y1 = s.y1 + shQ.second;
            }
            osegs.push_back(os);
        }

        auto segIntersect = [](double ax, double ay, double bx, double by,
                               double cx, double cy, double dx, double dy,
                               double& outT, double& outU, double& outIx, double& outIy) -> bool {
            double rx = bx - ax, ry = by - ay;
            double sx = dx - cx, sy = dy - cy;
            double denom = rx * sy - ry * sx;
            if (std::abs(denom) < 1e-6) return false;
            double qpx = cx - ax, qpy = cy - ay;
            double t = (qpx * sy - qpy * sx) / denom;
            double u = (qpx * ry - qpy * rx) / denom;
            if (t > 1e-4 && t < 1.0 - 1e-4 && u > 1e-4 && u < 1.0 - 1e-4) {
                outT = t;
                outU = u;
                outIx = ax + t * rx;
                outIy = ay + t * ry;
                return true;
            }
            return false;
        };

        for (int pass = 0; pass < 16; ++pass) {
            size_t m = osegs.size();
            if (m < 4) break;
            bool trimmed = false;
            size_t maxGap = std::min<size_t>(8, m / 2);
            for (size_t gap = 2; gap <= maxGap && !trimmed; ++gap) {
                for (size_t i = 0; i < m; ++i) {
                    size_t j = (i + gap) % m;
                    double t = 0.0, u = 0.0, ix = 0.0, iy = 0.0;
                    if (segIntersect(osegs[i].x0, osegs[i].y0, osegs[i].x2, osegs[i].y2,
                                     osegs[j].x0, osegs[j].y0, osegs[j].x2, osegs[j].y2,
                                     t, u, ix, iy)) {
                        if (osegs[i].isQuad) {
                            osegs[i].x1 = osegs[i].x0 + (osegs[i].x1 - osegs[i].x0) * t;
                            osegs[i].y1 = osegs[i].y0 + (osegs[i].y1 - osegs[i].y0) * t;
                        }
                        osegs[i].x2 = ix;
                        osegs[i].y2 = iy;

                        if (osegs[j].isQuad) {
                            osegs[j].x1 = osegs[j].x1 + (osegs[j].x2 - osegs[j].x1) * u;
                            osegs[j].y1 = osegs[j].y1 + (osegs[j].y2 - osegs[j].y1) * u;
                        }
                        osegs[j].x0 = ix;
                        osegs[j].y0 = iy;

                        std::vector<OffsetSeg> nextSegs;
                        nextSegs.reserve(m - (gap - 1));
                        for (size_t k = 0; k < m; ++k) {
                            size_t dist = (k + m - i) % m;
                            if (dist > 0 && dist < gap) continue;
                            nextSegs.push_back(osegs[k]);
                        }
                        osegs = std::move(nextSegs);
                        trimmed = true;
                        break;
                    }
                }
            }
            if (!trimmed) break;
        }

        if (osegs.empty()) continue;

        wuxm::PathFigure fig;
        fig.IsFilled(true);
        fig.IsClosed(true);
        fig.StartPoint(MapPt(osegs[0].x0, osegs[0].y0));
        for (const auto& os : osegs) {
            if (!os.isQuad) {
                wuxm::LineSegment seg;
                seg.Point(MapPt(os.x2, os.y2));
                fig.Segments().Append(seg);
            } else {
                wuxm::QuadraticBezierSegment seg;
                seg.Point1(MapPt(os.x1, os.y1));
                seg.Point2(MapPt(os.x2, os.y2));
                fig.Segments().Append(seg);
            }
        }
        geom.Figures().Append(fig);
    }

    return geom;
}


struct GlassStyleSpec {
    double capRatio;
    double pad;
    double tracking;
    double rimThickness;
    float blurRadius;
};

inline GlassStyleSpec GetGlassStyleSpec(const std::wstring& style) {
    if (style == L"glassTower") return {2.05, 2.5, 0.015, 1.6, 20.0f};
    if (style == L"glassPinstripe") return {1.38, 2.0, -0.030, 0.9, 12.0f};
    return {1.38, 2.5, -0.022, 1.9, 20.0f};
}

struct VectorLayoutMetrics {
    double scaleX = 0.1;
    double scaleY = 0.1;
    double padX = 2.0;
    double padY = 2.0;
    double slotH = 150.0;
    double slotOverlapX = 0.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
};

VectorLayoutMetrics ComputeVectorLayoutMetrics(const std::wstring& style, bool showSec) {
    const GlassStyleSpec spec = GetGlassStyleSpec(style);
    const double capH = g_settings.clockFontSize * (showSec ? 0.80 : 1.0) * spec.capRatio;

    VectorLayoutMetrics m;
    m.scaleX = capH / 1000.0;
    m.scaleY = m.scaleX;
    if (style == L"glassTower") {
        const double stretch = g_settings.clearline.verticalStretch / 175.0;
        m.scaleY *= stretch;
        GetTallWeightOffset(stretch, m.offsetX, m.offsetY);
    }
    m.padX = spec.pad + std::max(0.0, m.offsetX) * m.scaleX * 1.5;
    m.padY = spec.pad + std::max(0.0, m.offsetY) * m.scaleY * 1.5;
    m.slotH = 1000.0 * m.scaleY + 2.0 * m.padY;
    m.slotOverlapX = m.padX - capH * spec.tracking * 0.5;
    return m;
}

struct GlassGlyph {
    double width;
    wuxm::PathGeometry outline{nullptr};
};

GlassGlyph MakeGlassGlyph(const std::wstring& style, wchar_t ch, bool showSec,
                          const VectorLayoutMetrics& m) {
    const auto& glyph = GetVectorGlyph(style, ch);
    const bool isColon = ch == L':';
    const double advance = showSec && !isColon ? GetVectorTabularAdvanceRatio(style) : glyph.advanceRatio;
    const double shiftX = (advance - glyph.advanceRatio) * 1000.0 * m.scaleX * 0.5;

    return {advance * 1000.0 * m.scaleX + 2.0 * m.padX,
            BuildVectorPathGeometry(glyph.pathData, m.scaleX, m.scaleY, m.padX + shiftX, m.padY,
                                    m.offsetX, m.offsetY, isColon && style == L"glassTower")};
}

void UpdateGlassClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_glassVectorSlots) return;

    const std::wstring& style = g_settings.clockStyle;
    const bool showSec = g_settings.showSeconds;
    wchar_t chars[9];
    swprintf_s(chars, L"%02d:%02d:%02d", displayHour, minute, second);

    const auto m = ComputeVectorLayoutMetrics(style, showSec);
    const size_t count = std::min<size_t>(g_glassVectorSlots->size(), showSec ? 8 : 5);
    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_glassVectorSlots)[i];
        if (!slot.container || !slot.mainPath) continue;

        if (i == 0 && is12h && displayHour < 10) {
            slot.container.Visibility(wux::Visibility::Collapsed);
            slot.lastChar = 0;
            continue;
        }
        slot.container.Visibility(wux::Visibility::Visible);
        if (slot.lastChar == chars[i]) continue;
        slot.lastChar = chars[i];

        const GlassGlyph glyph = MakeGlassGlyph(style, chars[i], showSec, m);
        slot.container.Width(glyph.width);
        if (slot.glassHost) slot.glassHost.Width(glyph.width);
        slot.mainPath.Width(glyph.width);
        slot.mainPath.Data(glyph.outline);
        if (slot.maskPath != slot.mainPath) {
            slot.maskPath.Width(glyph.width);
            slot.maskPath.Data(MakeGlassGlyph(style, chars[i], showSec, m).outline);
        }

        try {
            auto mask = slot.maskPath.GetAlphaMask();
            if (slot.effectHost.maskBrush) slot.effectHost.maskBrush.Mask(mask);
            if (slot.effectHost.edgeBrush) slot.effectHost.edgeBrush.SetSourceParameter(L"Mask", mask);
            if (slot.effectHost.dropShadow) slot.effectHost.dropShadow.Mask(mask);
        } catch (...) {}
    }
}

wuxc::TextBlock MakeGlassHeaderText(double fontSize, wu::Color color) {
    wuxc::TextBlock text;
    text.FontSize(fontSize);
    text.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    text.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    text.Foreground(wuxm::SolidColorBrush(color));
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    return text;
}

wuxc::StackPanel BuildGlassHeaderRow(bool isShadow, wu::Color base, wux::HorizontalAlignment align) {
    const bool showDate = g_settings.showDateCapsule;
    const bool is12h = g_settings.timeFormat == L"12h";
    const double size = std::max(18.0, g_settings.clockFontSize * 0.21);
    const wu::Color color = isShadow ? wu::ColorHelper::FromArgb(75, 0, 0, 0)
                                     : wu::ColorHelper::FromArgb(245, base.R, base.G, base.B);

    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.HorizontalAlignment(align);
    row.VerticalAlignment(wux::VerticalAlignment::Center);
    if (isShadow) row.Margin(wux::Thickness{0.0, 1.5, 0.0, 0.0});

    if (showDate) {
        auto date = MakeGlassHeaderText(size, color);
        if (!isShadow) date.Name(L"WindhawkGlassDateText");
        row.Children().Append(date);
        (isShadow ? g_glassDateShadow : g_glassDateText) = date;
    }
    if (showDate && is12h) {
        auto separator = MakeGlassHeaderText(
            size * 0.90, isShadow ? wu::ColorHelper::FromArgb(55, 0, 0, 0)
                                  : wu::ColorHelper::FromArgb(165, base.R, base.G, base.B));
        separator.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
        separator.Text(L"  •  ");
        row.Children().Append(separator);
    }
    if (is12h) {
        auto amPm = MakeGlassHeaderText(size * 0.90, color);
        if (!isShadow) amPm.Name(L"WindhawkGlassAmPmText");
        row.Children().Append(amPm);
        (isShadow ? g_glassAmPmShadow : g_ampmTextBlock) = amPm;
    }
    return row;
}

wuxc::StackPanel BuildGlassDigitRow(const std::wstring& style, wu::Color color,
                                    wux::HorizontalAlignment align) {
    const bool showSec = g_settings.showSeconds;
    Look look = g_settings.look;
    look.clear = g_settings.clearline.clear;
    const int glassLevel = ClearLevel(GetEffectiveLiquidGlass(style), look.clear);
    const GlassStyleSpec spec = GetGlassStyleSpec(style);
    const auto m = ComputeVectorLayoutMetrics(style, showSec);

    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.HorizontalAlignment(align);
    row.VerticalAlignment(wux::VerticalAlignment::Center);
    row.Spacing(0.0);

    const size_t slotCount = showSec ? 8 : 5;
    g_glassVectorSlots.emplace();
    g_glassVectorSlots->reserve(slotCount);

    for (size_t i = 0; i < slotCount; ++i) {
        const GlassGlyph glyph = MakeGlassGlyph(style, i == 2 || i == 5 ? L':' : L'0', showSec, m);

        wuxc::Grid container;
        container.Width(glyph.width);
        container.Height(m.slotH);
        container.Margin(wux::Thickness{-m.slotOverlapX, 0.0, -m.slotOverlapX, 0.0});

        wuxc::Grid glassHost;
        glassHost.Width(glyph.width);
        glassHost.Height(m.slotH);
        container.Children().Append(glassHost);

        wuxs::Path path;
        path.Width(glyph.width);
        path.Height(m.slotH);
        path.Stretch(wuxm::Stretch::None);
        StyleGlassFace(path, color, glassLevel, spec.rimThickness, glassLevel > 0, look);
        path.Data(glyph.outline);
        container.Children().Append(path);
        auto maskPath = AddGlassMask(container, path, color, glassLevel, spec.rimThickness, glassLevel > 0, look,
                                     [&] {
                                         return MakeGlassGlyph(style, i == 2 || i == 5 ? L':' : L'0', showSec, m)
                                             .outline;
                                     });

        GlassDigitSlot slot;
        slot.container = container;
        slot.glassHost = glassHost;
        slot.mainPath = path;
        slot.maskPath = maskPath;
        slot.lastChar = 0;
        slot.effectHost = AttachLiquidGlassBackdrop(glassHost, maskPath.GetAlphaMask(), glassLevel, look,
                                                    g_settings.clearline.showShadow, spec.blurRadius, 4.5f);
        g_glassVectorSlots->push_back(std::move(slot));
        row.Children().Append(container);
    }
    return row;
}

wux::UIElement BuildGlassClock(const std::wstring& style) {
    wuxc::Grid root;
    root.Name(L"WindhawkGlassClockContainer");
    ApplyAlignmentAndMargin(root);

    const std::wstring& position = g_settings.clockAlignment;
    const bool isLeft = position == L"left" || position == L"bottomLeft";
    const auto align = isLeft ? wux::HorizontalAlignment::Left
                     : position == L"right" ? wux::HorizontalAlignment::Right
                                            : wux::HorizontalAlignment::Center;
    const wu::Color color = g_settings.clearline.hasCustomTextColor ? g_settings.clearline.textColor
                                                                    : wu::Colors::White();

    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Vertical);
    content.HorizontalAlignment(align);

    if (g_settings.showDateCapsule || g_settings.timeFormat == L"12h") {
        wuxc::Grid header;
        header.HorizontalAlignment(align);
        header.Margin(wux::Thickness{0.0, 0.0, 0.0, 12.0});
        if (g_settings.clearline.showShadow) {
            header.Children().Append(BuildGlassHeaderRow(true, color, align));
        }
        header.Children().Append(BuildGlassHeaderRow(false, color, align));
        header.Opacity(g_settings.look.Of(kDate));
        content.Children().Append(header);
    }

    auto digitRow = BuildGlassDigitRow(style, color, align);
    digitRow.Opacity(g_settings.look.Of(kDigits));
    content.Children().Append(digitRow);

    if (g_settings.showBatteryStatus) {
        if (auto battery = CreateBatteryCapsule(isLeft)) content.Children().Append(battery);
    }

    root.Children().Append(content);
    UpdateTimeAndDate();
    return root;
}


struct StackedSpec {
    PCWSTR containerName;
    PCWSTR font;
    double scale;
    uint16_t hourWeight;
    uint16_t minuteWeight;
    uint8_t minuteAlpha;
    uint8_t hourShadowAlpha;
    uint8_t minuteShadowAlpha;
    double shadowOffsetY;
    double rowOverlap;
    int tracking;
};

inline StackedSpec GetStackedSpec(const std::wstring& variant) {
    if (variant == L"segoe") {
        return {L"WindhawkStackedDuetContainer", L"Segoe UI Variable Display",
                1.25, 600, 200, 215, 90, 70, 4.0, 0.16, -30};
    }
    if (variant == L"impact") {
        return {L"WindhawkStackedPosterContainer", L"Impact",
                1.30, 400, 400, 255, 130, 130, 5.0, 0.22, 10};
    }
    return {L"WindhawkStackedSignalContainer", L"Bahnschrift",
            1.25, 600, 600, 192, 100, 80, 4.0, 0.18, -25};
}

wuxc::TextBlock MakeStackedLabel(double size, winrt::Windows::UI::Text::FontWeight weight, uint8_t alpha) {
    wuxc::TextBlock label;
    label.FontSize(size);
    label.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    label.FontWeight(weight);
    label.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(alpha, 255, 255, 255)));
    return label;
}

wuxc::Border MakeStackedCapsule(double radius, double padX, double padY, double bottomMargin,
                                wux::HorizontalAlignment align) {
    wuxc::Border capsule;
    capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, 255, 255, 255)));
    capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(52, 255, 255, 255)));
    capsule.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
    capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(radius));
    capsule.Padding(wux::Thickness{padX, padY, padX, padY});
    capsule.Margin(wux::Thickness{0.0, 0.0, 0.0, bottomMargin});
    capsule.HorizontalAlignment(align);
    capsule.Background().Opacity(g_settings.look.Of(kCard));
    capsule.BorderBrush().Opacity(g_settings.look.Of(kCard));
    return capsule;
}

void AppendStackedHeader(const wuxc::StackPanel& content, wux::HorizontalAlignment align) {
    using winrt::Windows::UI::Text::FontWeights;
    const bool is12h = g_settings.timeFormat == L"12h";

    if (g_settings.showDateCapsule) {
        wuxc::StackPanel line;
        line.Orientation(wuxc::Orientation::Horizontal);
        line.VerticalAlignment(wux::VerticalAlignment::Center);

        auto date = MakeStackedLabel(16.0, FontWeights::Medium(), 250);
        date.Name(L"WindhawkStackedDateText");
        line.Children().Append(date);
        g_dateTextBlock = date;

        if (is12h) {
            auto separator = MakeStackedLabel(15.0, FontWeights::Normal(), 160);
            separator.Text(L"  •  ");
            line.Children().Append(separator);

            auto amPm = MakeStackedLabel(15.0, FontWeights::SemiBold(), 255);
            amPm.Name(L"WindhawkStackedAmPmText");
            line.Children().Append(amPm);
            g_ampmTextBlock = amPm;
        }

        auto capsule = MakeStackedCapsule(18.0, 18.0, 5.0, 14.0, align);
        capsule.Name(L"WindhawkStackedDateCapsule");
        line.Opacity(g_settings.look.Of(kDate));
        capsule.Child(line);
        content.Children().Append(capsule);
    } else if (is12h) {
        auto amPm = MakeStackedLabel(14.0, FontWeights::SemiBold(), 255);
        amPm.Name(L"WindhawkStackedAmPmText");
        g_ampmTextBlock = amPm;
        amPm.Opacity(g_settings.look.Of(kDate));

        auto capsule = MakeStackedCapsule(12.0, 14.0, 4.0, 12.0, align);
        capsule.Child(amPm);
        content.Children().Append(capsule);
    }
}

wuxc::Grid MakeStackedGlassRow(const DWriteFontContext& font, wu::Color color, PCWSTR pathName,
                               wux::HorizontalAlignment align, double shadowOffsetY,
                               wuxs::Path& path, wuxs::Path& maskPath, std::optional<GlassEffectHost>& glass) {
    const double rowW = g_stackedGlassRowW;
    Look look = g_settings.look;
    look.clear = g_settings.stacked.clear;
    const int level = ClearLevel(g_settings.stacked.liquidGlass, look.clear);
    const double rim = std::clamp(font.emSize * 0.010, 1.3, 2.2);

    wuxc::Grid row;
    row.Width(rowW);
    row.Height(font.slotH);
    row.HorizontalAlignment(align);

    wuxc::Grid host;
    host.Width(rowW);
    host.Height(font.slotH);
    row.Children().Append(host);

    path = wuxs::Path();
    path.Name(pathName);
    path.Width(rowW);
    path.Height(font.slotH);
    path.Stretch(wuxm::Stretch::None);
    StyleGlassFace(path, color, level, rim, true, look);
    path.Data(BuildDWriteStringGeometry(font, L"00", rowW, g_stackedGlassAlign));
    row.Children().Append(path);

    maskPath = AddGlassMask(row, path, color, level, rim, true, look, [&] {
        return BuildDWriteStringGeometry(font, L"00", rowW, g_stackedGlassAlign);
    });
    row.Opacity(look.Of(kDigits));

    glass = AttachLiquidGlassBackdrop(host, maskPath.GetAlphaMask(), level, look, g_settings.stacked.showShadow,
                                      20.0f, static_cast<float>(shadowOffsetY));
    return row;
}

bool AppendStackedGlassRows(const wuxc::StackPanel& content, const StackedSpec& spec, PCWSTR font,
                            double fontSize, wu::Color hourColor, wu::Color minuteColor,
                            wux::HorizontalAlignment align) {
    auto hourFont = CreateDWriteFontContext(font, spec.hourWeight, fontSize, spec.tracking);
    auto minuteFont = CreateDWriteFontContext(font, spec.minuteWeight, fontSize, spec.tracking);
    if (!hourFont.valid || !minuteFont.valid) return false;

    auto rowWidth = [](const DWriteFontContext& f) {
        return 2.0 * f.tabularAdvanceDip + std::max(0.0, f.extraCharSpacingDip) + 2.0 * f.padX;
    };
    g_stackedGlassRowW = std::max(rowWidth(hourFont), rowWidth(minuteFont));
    g_stackedGlassAlign = align == wux::HorizontalAlignment::Left ? -1
                        : align == wux::HorizontalAlignment::Right ? 1 : 0;
    g_stackedHourDWrite = hourFont;
    g_stackedMinDWrite = minuteFont;

    content.Children().Append(MakeStackedGlassRow(hourFont, hourColor, L"WindhawkStackedHourPath",
                                                  align, spec.shadowOffsetY,
                                                  g_stackedHourPath, g_stackedHourMask,
                                                  g_stackedHourGlass));
    auto minuteRow = MakeStackedGlassRow(minuteFont, minuteColor, L"WindhawkStackedMinPath",
                                         align, spec.shadowOffsetY,
                                         g_stackedMinPath, g_stackedMinMask,
                                         g_stackedMinGlass);
    minuteRow.Margin(wux::Thickness{0.0, -hourFont.padY * 1.15 + g_settings.stacked.rowSpacing, 0.0, 0.0});
    content.Children().Append(minuteRow);
    return true;
}

wuxc::TextBlock MakeStackedDigits(PCWSTR font, double fontSize, uint16_t weight, wu::Color color,
                                  int tracking, wux::HorizontalAlignment align) {
    wuxc::TextBlock text;
    text.FontSize(fontSize);
    text.FontFamily(wuxm::FontFamily(font));
    text.FontWeight(winrt::Windows::UI::Text::FontWeight{weight});
    text.Foreground(wuxm::SolidColorBrush(color));
    text.HorizontalAlignment(align);
    text.TextAlignment(align == wux::HorizontalAlignment::Left ? wux::TextAlignment::Left
                       : align == wux::HorizontalAlignment::Right ? wux::TextAlignment::Right
                                                                  : wux::TextAlignment::Center);
    if (tracking != 0) text.CharacterSpacing(tracking);
    wuxd::Typography::SetNumeralAlignment(text, wux::FontNumeralAlignment::Tabular);
    return text;
}

wuxc::Grid MakeStackedTextRow(PCWSTR font, double fontSize, uint16_t weight, wu::Color color,
                              uint8_t shadowAlpha, const StackedSpec& spec, PCWSTR name,
                              wux::HorizontalAlignment align,
                              wuxc::TextBlock& text, wuxc::TextBlock& shadow) {
    wuxc::Grid row;
    row.HorizontalAlignment(align);

    if (g_settings.stacked.showShadow) {
        shadow = MakeStackedDigits(font, fontSize, weight, wu::ColorHelper::FromArgb(shadowAlpha, 0, 0, 0),
                                   spec.tracking, align);
        shadow.Margin(wux::Thickness{0.0, spec.shadowOffsetY, 0.0, 0.0});
        row.Children().Append(shadow);
    }
    text = MakeStackedDigits(font, fontSize, weight, color, spec.tracking, align);
    text.Name(name);
    row.Children().Append(text);
    row.Opacity(g_settings.look.Of(kDigits));
    return row;
}

wux::UIElement BuildStackedClock() {
    const StackedSettings& options = g_settings.stacked;
    const StackedSpec spec = GetStackedSpec(options.variant);

    wuxc::Grid root;
    root.Name(spec.containerName);
    ApplyAlignmentAndMargin(root);

    const std::wstring& position = g_settings.clockAlignment;
    const bool isLeft = position == L"left" || position == L"bottomLeft";
    const auto align = isLeft ? wux::HorizontalAlignment::Left
                     : position == L"right" ? wux::HorizontalAlignment::Right
                                            : wux::HorizontalAlignment::Center;

    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Vertical);
    content.HorizontalAlignment(align);
    AppendStackedHeader(content, align);

    const double fontSize = g_settings.clockFontSize * spec.scale;
    PCWSTR font = options.fontFamily.empty() ? spec.font : options.fontFamily.c_str();

    wu::Color hourColor = wu::Colors::White();
    wu::Color minuteColor = wu::ColorHelper::FromArgb(spec.minuteAlpha, 255, 255, 255);
    if (options.hasCustomTextColor) hourColor = minuteColor = options.textColor;
    if (options.minuteOpacity > 0) {
        minuteColor.A = static_cast<uint8_t>((options.minuteOpacity * 255 + 50) / 100);
    }

    const bool glass = ClearLevel(options.liquidGlass, options.clear) > 0 &&
                       AppendStackedGlassRows(content, spec, font, fontSize, hourColor, minuteColor, align);
    if (!glass) {
        content.Children().Append(MakeStackedTextRow(
            font, fontSize, spec.hourWeight, hourColor, spec.hourShadowAlpha, spec,
            L"WindhawkStackedHourText", align, g_stackedHourText, g_stackedHourShadow));
        auto minuteRow = MakeStackedTextRow(
            font, fontSize, spec.minuteWeight, minuteColor, spec.minuteShadowAlpha, spec,
            L"WindhawkStackedMinText", align, g_stackedMinText, g_stackedMinShadow);
        minuteRow.Margin(wux::Thickness{0.0, -fontSize * spec.rowOverlap + options.rowSpacing, 0.0, 0.0});
        content.Children().Append(minuteRow);
    }

    if (g_settings.showBatteryStatus) {
        if (auto battery = CreateBatteryCapsule(isLeft)) content.Children().Append(battery);
    }

    root.Children().Append(content);
    UpdateTimeAndDate();
    return root;
}


struct TerminalPalette {
    wu::Color primary;
    wu::Color accent;
};

inline TerminalPalette GetTerminalPalette(const std::wstring& preset) {
    auto rgb = [](uint8_t r, uint8_t g, uint8_t b) { return wu::ColorHelper::FromArgb(255, r, g, b); };
    if (preset == L"green") return {rgb(0, 255, 0), rgb(128, 255, 128)};
    if (preset == L"cyan") return {rgb(34, 211, 238), rgb(165, 243, 252)};
    if (preset == L"white") return {rgb(248, 250, 252), rgb(203, 213, 225)};
    return {rgb(251, 191, 36), rgb(253, 230, 138)};
}

inline wu::Color WithAlpha(wu::Color color, int alpha) {
    color.A = static_cast<uint8_t>(alpha);
    return color;
}

wuxc::TextBlock MakeTerminalText(double size, wu::Color color, bool bold = false) {
    wuxc::TextBlock text;
    text.FontSize(size);
    text.FontFamily(wuxm::FontFamily(L"Cascadia Mono, Consolas"));
    if (bold) text.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    text.Foreground(wuxm::SolidColorBrush(color));
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    return text;
}

wuxc::StackPanel BuildTerminalPrompt(const TerminalPalette& palette, double scale, double rightGap) {
    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.HorizontalAlignment(wux::HorizontalAlignment::Left);
    row.VerticalAlignment(wux::VerticalAlignment::Center);
    row.Margin(wux::Thickness{0.0, 0.0, rightGap, 0.0});

    auto prompt = MakeTerminalText(13.0 * scale, wu::ColorHelper::FromArgb(145, 255, 255, 255));
    prompt.Name(L"WindhawkTerminalPromptText");
    prompt.Text(L"PS C:\\Windows\\LockApp> clock --ansi ");
    row.Children().Append(prompt);

    auto cursor = MakeTerminalText(12.5 * scale, palette.primary);
    cursor.Name(L"WindhawkTerminalCursorText");
    cursor.Text(L"█");
    row.Children().Append(cursor);
    g_terminalCursorText = cursor;
    return row;
}

wuxc::StackPanel BuildTerminalStatus(const TerminalPalette& palette, double scale) {
    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.HorizontalAlignment(wux::HorizontalAlignment::Right);
    row.VerticalAlignment(wux::VerticalAlignment::Center);

    if (g_settings.timeFormat == L"12h") {
        auto amPm = MakeTerminalText(11.5 * scale, palette.accent, true);
        amPm.Name(L"WindhawkTerminalAmPmText");
        g_ampmTextBlock = amPm;

        wuxc::Border pill;
        pill.Background(wuxm::SolidColorBrush(WithAlpha(palette.primary, 36)));
        pill.BorderBrush(wuxm::SolidColorBrush(WithAlpha(palette.primary, 110)));
        pill.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
        pill.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
        pill.Padding(wux::Thickness{6.0 * scale, 1.0 * scale, 6.0 * scale, 1.0 * scale});
        pill.Margin(wux::Thickness{0.0, 0.0, g_settings.showSeconds ? 8.0 * scale : 0.0, 0.0});
        pill.VerticalAlignment(wux::VerticalAlignment::Center);
        pill.Child(amPm);
        row.Children().Append(pill);
    }
    if (g_settings.showSeconds) {
        auto seconds = MakeTerminalText(13.5 * scale, palette.accent, true);
        seconds.Name(L"WindhawkTerminalSecText");
        row.Children().Append(seconds);
        g_secTextBlock = seconds;
    }
    return row;
}

void AppendTerminalHeader(const wuxc::StackPanel& content, const TerminalPalette& palette, double scale) {
    const bool showPrompt = g_settings.terminal.showPromptBar;
    const bool showStatus = g_settings.timeFormat == L"12h" || g_settings.showSeconds;
    if (!showPrompt && !showStatus) return;

    wuxc::Grid bar;
    bar.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    bar.Margin(wux::Thickness{0.0, 0.0, 0.0, 11.0 * scale});

    if (showPrompt) {
        wuxc::ColumnDefinition left;
        left.Width(wux::GridLengthHelper::FromValueAndType(1.0, wux::GridUnitType::Star));
        wuxc::ColumnDefinition right;
        right.Width(wux::GridLengthHelper::Auto());
        bar.ColumnDefinitions().Append(left);
        bar.ColumnDefinitions().Append(right);
        bar.Children().Append(BuildTerminalPrompt(palette, scale, showStatus ? 20.0 * scale : 0.0));
    }
    if (showStatus) {
        auto status = BuildTerminalStatus(palette, scale);
        if (showPrompt) wuxc::Grid::SetColumn(status, 1);
        bar.Children().Append(status);
    }
    bar.Opacity(g_settings.look.Of(kOther));
    content.Children().Append(bar);
}

wuxc::TextBlock MakeBannerText(double size, PCWSTR name) {
    wuxc::TextBlock text;
    text.Name(name);
    text.FontSize(size);
    text.FontFamily(wuxm::FontFamily(L"Cascadia Mono, Consolas"));
    text.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
    text.LineHeight(size);
    text.TextAlignment(wux::TextAlignment::Left);
    text.HorizontalAlignment(wux::HorizontalAlignment::Center);
    return text;
}

void AttachTerminalGlow(const wuxc::Grid& host, const wuxc::TextBlock& art, wu::Color color) {
    try {
        auto compositor = wuxh::ElementCompositionPreview::GetElementVisual(host).Compositor();

        auto shadow = compositor.CreateDropShadow();
        shadow.Color(color);
        shadow.BlurRadius(16.0f);
        shadow.Opacity(0.75f);
        shadow.Offset(winrt::Windows::Foundation::Numerics::float3{0.0f, 0.0f, 0.0f});
        shadow.Mask(art.GetAlphaMask());

        auto visual = compositor.CreateSpriteVisual();
        visual.RelativeSizeAdjustment(winrt::Windows::Foundation::Numerics::float2{1.0f, 1.0f});
        visual.Shadow(shadow);
        wuxh::ElementCompositionPreview::SetElementChildVisual(host, visual);
    } catch (...) {
        Wh_Log(L"Failed to attach Composition phosphor glow for Block Terminal");
    }
}

wuxc::Grid BuildTerminalArt(const TerminalPalette& palette, double size, bool hasCard) {
    const bool glow = g_settings.terminal.showGlow;

    wuxc::Grid grid;
    grid.HorizontalAlignment(wux::HorizontalAlignment::Center);
    grid.Margin(wux::Thickness{0.0, 0.0, 0.0, size * 0.60});
    try {
        wuxh::ElementCompositionPreview::GetElementVisual(grid).Scale(
            winrt::Windows::Foundation::Numerics::float3{1.0f, 1.10f, 1.0f});
    } catch (...) {
        Wh_Log(L"Failed to apply Composition vertical scale for Block Terminal");
    }

    wuxc::Grid glowHost;
    glowHost.Name(L"WindhawkTerminalGlowHost");
    glowHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    glowHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
    glowHost.IsHitTestVisible(false);
    if (glow) {
        glowHost.Opacity(g_settings.look.Of(kGlow));
        grid.Children().Append(glowHost);
        g_terminalGlowHost = glowHost;
    }

    if (!hasCard) {
        auto shadow = MakeBannerText(size, L"WindhawkTerminalShadowGlowText");
        shadow.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(glow ? 120 : 155, 0, 0, 0)));
        shadow.Margin(wux::Thickness{0.0, 2.0, 0.0, 0.0});
        shadow.Opacity(g_settings.look.Of(kDigits));
        grid.Children().Append(shadow);
        g_terminalGlowText = shadow;
    }

    auto art = MakeBannerText(size, L"WindhawkTerminalMainText");
    art.Foreground(g_terminalPrimaryBrush);
    grid.Children().Append(Fade(art, g_settings.look, kDigits));
    g_terminalArtText = art;

    if (glow) AttachTerminalGlow(glowHost, art, palette.primary);
    return grid;
}

void AppendTerminalDate(const wuxc::StackPanel& content, const TerminalPalette& palette,
                        double scale, bool hasCard) {
    if (hasCard) {
        wuxs::Rectangle divider;
        divider.Height(1.0);
        divider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        divider.Fill(wuxm::SolidColorBrush(
            WithAlpha(palette.primary, std::min(45, g_settings.terminal.cardOpacity))));
        divider.Margin(wux::Thickness{0.0, 15.4 * scale, 0.0, 11.0 * scale});
        divider.Opacity(g_settings.look.Of(kCard));
        content.Children().Append(divider);
    }

    auto date = MakeTerminalText(14.5 * scale, WithAlpha(palette.accent, 220));
    date.Name(L"WindhawkTerminalDateText");
    date.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    date.HorizontalAlignment(wux::HorizontalAlignment::Center);
    if (!hasCard) date.Margin(wux::Thickness{0.0, 17.6 * scale, 0.0, 0.0});
    date.Opacity(g_settings.look.Of(kDate));
    content.Children().Append(date);
    g_dateTextBlock = date;
}

wuxc::Border BuildTerminalCard(const wuxc::StackPanel& content, const TerminalPalette& palette, double scale,
                               const Look& look) {
    const int opacity = g_settings.terminal.cardOpacity;

    wuxc::Border card;
    card.Name(L"WindhawkTerminalCard");
    card.Background(wuxm::SolidColorBrush(
        wu::ColorHelper::FromArgb(static_cast<uint8_t>(opacity), 8, 12, 20)));
    card.BorderBrush(wuxm::SolidColorBrush(WithAlpha(palette.primary, std::min(65, opacity))));
    card.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
    card.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
    card.Padding(wux::Thickness{26.0 * scale, 19.8 * scale, 26.0 * scale, 19.8 * scale});
    card.HorizontalAlignment(wux::HorizontalAlignment::Center);
    card.Child(content);
    card.Background().Opacity(look.Of(kCard));
    card.BorderBrush().Opacity(look.Of(kCard));
    return card;
}

wux::UIElement BuildTerminalClock() {
    wuxc::Grid root;
    root.Name(L"WindhawkTerminalShadowContainer");
    ApplyAlignmentAndMargin(root);

    const TerminalPalette palette = GetTerminalPalette(g_settings.terminal.colorPreset);
    const double artSize = std::max(8.0, g_settings.clockFontSize * 0.175);
    const double scale = std::clamp(artSize / 28.875, 0.7, 1.8);
    const bool hasCard = g_settings.terminal.cardOpacity > 0;

    g_terminalPrimaryBrush = wuxm::SolidColorBrush(palette.primary);
    g_terminalGlowBrush = wuxm::SolidColorBrush(WithAlpha(palette.primary, 145));

    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Vertical);
    content.HorizontalAlignment(wux::HorizontalAlignment::Center);
    AppendTerminalHeader(content, palette, scale);
    content.Children().Append(BuildTerminalArt(palette, artSize, hasCard));
    if (g_settings.showDateCapsule) AppendTerminalDate(content, palette, scale, hasCard);

    wuxc::StackPanel outer;
    outer.Orientation(wuxc::Orientation::Vertical);
    outer.HorizontalAlignment(wux::HorizontalAlignment::Center);
    if (hasCard) {
        content.MinWidth(artSize * 23.5);
        outer.Children().Append(BuildTerminalCard(content, palette, scale, g_settings.look));
    } else {
        outer.Children().Append(content);
    }
    if (g_settings.showBatteryStatus) {
        if (auto battery = CreateBatteryCapsule(false, true)) outer.Children().Append(battery);
    }

    root.Children().Append(outer);
    UpdateTimeAndDate();
    return root;
}


std::wstring ArtDateText() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    WCHAR date[128] = L"";
    GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, date, ARRAYSIZE(date));
    return date;
}

void ShowClearlineArt(const wuxc::StackPanel& panel, std::shared_ptr<ArtState>& state,
                      const std::wstring& time, double px, const std::optional<wu::Color>& tint,
                      int ownGlass, Look look) {
    const auto& cfg = g_settings.clearline;
    const wu::Color color = tint.value_or(cfg.hasCustomTextColor ? cfg.textColor : wu::Colors::White());
    look.clear = look.clear || (!tint && cfg.clear);
    const int glass = ClearLevel(ownGlass >= 0 ? ownGlass : GetEffectiveLiquidGlass(L"clearline"), look.clear);

    if (!state || state->slots.size() != time.size() || panel.Children().Size() == 0) {
        state = std::make_shared<ArtState>();
        panel.Children().Clear();
        PCWSTR family = cfg.fontFamily.empty() ? L"Segoe UI Variable Display" : cfg.fontFamily.c_str();
        auto weight = ResolveFontWeight(cfg.fontWeight, winrt::Windows::UI::Text::FontWeights::SemiBold());
        state->font = CreateDWriteFontContext(family, weight.Weight, px, 0);
        const auto& ctx = *state->font;
        if (!ctx.valid) return;

        wuxc::StackPanel column;
        if (g_settings.showDateCapsule) {
            auto date = MakeHudText(L"", std::max(12.0, px * 0.16), color, family);
            date.HorizontalAlignment(wux::HorizontalAlignment::Center);
            date.Opacity(look.Of(kDate));
            column.Children().Append(date);
            state->date = date;
        }
        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.HorizontalAlignment(wux::HorizontalAlignment::Center);
        for (wchar_t ch : time) {
            const double slotW =
                (ch == L':' ? ctx.colonAdvanceDip : ctx.tabularAdvanceDip) + 2.0 * ctx.padX;
            GlassDigitSlot slot;
            slot.container = wuxc::Grid();
            slot.container.Width(slotW);
            slot.container.Height(ctx.slotH);
            slot.container.Margin(wux::Thickness{-ctx.padX, 0.0, -ctx.padX, 0.0});
            slot.glassHost = wuxc::Grid();
            slot.glassHost.Width(slotW);
            slot.glassHost.Height(ctx.slotH);
            slot.container.Children().Append(slot.glassHost);

            wuxs::Path path;
            path.Width(slotW);
            path.Height(ctx.slotH);
            const double rim = std::clamp(px * 0.011, 1.2, 2.2);
            StyleGlassFace(path, color, glass, rim, glass > 0, look);
            path.Data(BuildDWriteSingleGlyphGeometry(ctx, ch, slotW));
            slot.container.Children().Append(path);
            slot.mainPath = path;
            slot.maskPath = AddGlassMask(slot.container, path, color, glass, rim, glass > 0, look,
                                         [&] { return BuildDWriteSingleGlyphGeometry(ctx, ch, slotW); });
            slot.lastChar = ch;
            slot.effectHost = AttachLiquidGlassBackdrop(slot.glassHost, slot.maskPath.GetAlphaMask(), glass, look,
                                                        cfg.showShadow, 18.0f, 4.0f, false);
            row.Children().Append(slot.container);
            state->slots.push_back(slot);
        }
        row.Opacity(look.Of(kDigits));
        column.Children().Append(row);
        panel.Children().Append(column);
    }

    for (size_t i = 0; i < state->slots.size() && state->font; ++i) {
        auto& slot = state->slots[i];
        if (slot.lastChar == time[i]) continue;
        slot.lastChar = time[i];
        slot.mainPath.Data(BuildDWriteSingleGlyphGeometry(*state->font, time[i], slot.mainPath.Width()));
        if (slot.maskPath != slot.mainPath) {
            slot.maskPath.Data(BuildDWriteSingleGlyphGeometry(*state->font, time[i], slot.mainPath.Width()));
        }
        try {
            auto mask = slot.maskPath.GetAlphaMask();
            if (slot.effectHost.maskBrush) slot.effectHost.maskBrush.Mask(mask);
            if (slot.effectHost.edgeBrush) slot.effectHost.edgeBrush.SetSourceParameter(L"Mask", mask);
            if (slot.effectHost.dropShadow) slot.effectHost.dropShadow.Mask(mask);
        } catch (...) {}
    }
    if (state->date) state->date.Text(ArtDateText());
}

void ShowTerminalArt(const wuxc::StackPanel& panel, std::shared_ptr<ArtState>& state,
                     const std::wstring& time, double px, const std::optional<wu::Color>& tint,
                     const Look& look) {
    TerminalPalette palette = GetTerminalPalette(g_settings.terminal.colorPreset);
    if (tint) palette = {*tint, *tint};
    const double artSize = std::max(8.0, px * 0.175);
    const double scale = std::clamp(artSize / 28.875, 0.7, 1.8);
    const bool hasCard = g_settings.terminal.cardOpacity > 0;

    if (!state || panel.Children().Size() == 0) {
        state = std::make_shared<ArtState>();
        panel.Children().Clear();

        wuxc::StackPanel content;
        wuxc::Grid art;
        wuxc::Grid glowHost;
        glowHost.Opacity(look.Of(kGlow));
        art.Children().Append(glowHost);
        auto banner = MakeBannerText(artSize, L"WindhawkTerminalMainText");
        art.Children().Append(Fade(banner, look, kDigits));
        content.Children().Append(art);
        state->banner = banner;
        if (g_settings.terminal.showGlow) AttachTerminalGlow(glowHost, banner, palette.primary);

        if (g_settings.showDateCapsule) {
            auto date = MakeTerminalText(14.5 * scale, WithAlpha(palette.accent, 220), true);
            date.HorizontalAlignment(wux::HorizontalAlignment::Center);
            date.Margin(wux::Thickness{0.0, 16.0 * scale, 0.0, 0.0});
            date.Opacity(look.Of(kDate));
            content.Children().Append(date);
            state->date = date;
        }
        if (hasCard) {
            content.MinWidth(artSize * 23.5);
            panel.Children().Append(BuildTerminalCard(content, palette, scale, look));
        } else {
            panel.Children().Append(content);
        }
    }

    std::wstring banner = BuildBlockBanner(time.c_str());
    if (banner != state->shownBanner) {
        SetBlockBannerRuns(state->banner, banner, wuxm::SolidColorBrush(palette.primary),
                           wuxm::SolidColorBrush(WithAlpha(palette.primary, 145)));
        state->shownBanner = banner;
    }
    if (state->date) state->date.Text(ArtDateText());
}

void ShowVectorArt(const wuxc::StackPanel& panel, std::shared_ptr<ArtState>& state, const std::wstring& style,
                   const std::wstring& time, double px, wu::Color color, int ownGlass, const Look& look) {
    std::wstring chars;
    for (wchar_t ch : time) {
        if (ch == L':' || (ch >= L'0' && ch <= L'9')) chars += ch;
    }
    const bool tall = style == L"glassTower";
    const double scale = px * (tall ? 2.6 : 1.0) / 1000.0, pad = 2.5;
    const double weight = tall ? 20.0 : 0.0;
    const double inset = pad + weight * scale;
    const double slotH = 1000.0 * scale + 2 * inset;
    const int glass = ClearLevel(ownGlass >= 0 ? ownGlass : GetEffectiveLiquidGlass(style), look.clear);
    const double rim = style == L"glassPinstripe" ? 0.9 : 1.8;

    if (!state || state->slots.size() != chars.size() || panel.Children().Size() == 0) {
        state = std::make_shared<ArtState>();
        panel.Children().Clear();
        panel.Spacing(0);
        for (size_t i = 0; i < chars.size(); ++i) {
            GlassDigitSlot slot;
            slot.container = wuxc::Grid();
            slot.container.Height(slotH);
            slot.glassHost = wuxc::Grid();
            slot.glassHost.Height(slotH);
            slot.mainPath = wuxs::Path();
            slot.mainPath.Height(slotH);
            StyleGlassFace(slot.mainPath, color, glass, rim, true, look);
            slot.container.Children().Append(slot.glassHost);
            slot.container.Children().Append(slot.mainPath);
            slot.maskPath = AddGlassMask(slot.container, slot.mainPath, color, glass, rim, true, look,
                                         [] { return wuxm::Geometry{nullptr}; });
            slot.container.Opacity(look.Of(kDigits));
            panel.Children().Append(slot.container);
            state->slots.push_back(slot);
        }
    }

    for (size_t i = 0; i < state->slots.size(); ++i) {
        auto& slot = state->slots[i];
        const wchar_t ch = chars[i];
        if (slot.lastChar == ch) continue;

        const auto& glyph = GetVectorGlyph(style, ch);
        const double width = glyph.advanceRatio * 1000.0 * scale + 2 * inset;
        const bool resized = slot.container.Width() != width;
        slot.container.Width(width);
        slot.glassHost.Width(width);
        slot.mainPath.Width(width);
        slot.mainPath.Data(BuildVectorPathGeometry(glyph.pathData, scale, scale, inset, inset, weight,
                                                   weight, tall && ch == L':'));
        if (slot.maskPath != slot.mainPath) {
            slot.maskPath.Width(width);
            slot.maskPath.Data(BuildVectorPathGeometry(glyph.pathData, scale, scale, inset, inset, weight,
                                                       weight, tall && ch == L':'));
        }

        if (slot.lastChar == 0 || (resized && glass > 0)) {
            slot.effectHost = AttachLiquidGlassBackdrop(slot.glassHost, slot.maskPath.GetAlphaMask(), glass, look,
                                                        g_settings.clearline.showShadow, 18.0f, 4.0f, false);
        } else {
            try {
                auto mask = slot.maskPath.GetAlphaMask();
                if (slot.effectHost.maskBrush) slot.effectHost.maskBrush.Mask(mask);
                if (slot.effectHost.edgeBrush) slot.effectHost.edgeBrush.SetSourceParameter(L"Mask", mask);
                if (slot.effectHost.dropShadow) slot.effectHost.dropShadow.Mask(mask);
            } catch (...) {}
        }
        slot.lastChar = ch;
    }
}

wux::UIElement BuildClockElement() {
    const std::wstring& style = g_settings.clockStyle;
    if (IsGlassStyle(style)) return BuildGlassClock(style);
    if (IsStackedStyle(style)) return BuildStackedClock();

    static constexpr struct { PCWSTR id; wux::UIElement (*build)(); } kBuilders[] = {
        {L"clearline", BuildClearlineClock},
        {L"flapGlass", BuildFlapGlassClock},
        {L"flapClassic", BuildFlapClassicClock},
        {L"neonHud", BuildHudClock},
        {L"blockTerminal", BuildTerminalClock},
    };
    for (const auto& entry : kBuilders) {
        if (style == entry.id) return entry.build();
    }
    return nullptr;
}

void RemoveActiveClockElement() {
    if (!g_activeClockElement) {
        return;
    }
    if (g_lockRootGrid) {
        uint32_t index = 0;
        try {
            if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, index)) {
                g_lockRootGrid.Children().RemoveAt(index);
            }
        } catch (...) {}
    }
    g_activeClockElement = nullptr;
}

template <typename Element>
void DetachVisual(const Element& element) {
    if (!element) return;
    try {
        wuxh::ElementCompositionPreview::SetElementChildVisual(element, nullptr);
    } catch (...) {}
}

template <typename Slots>
void ReleaseDigitSlots(Slots& slots) {
    if (!slots) return;
    for (auto& slot : *slots) {
        DetachVisual(slot.glassHost);
        slot.glassHost = nullptr;
        slot.effectHost = {};
        slot.mainPath = nullptr;
        slot.maskPath = nullptr;
        slot.container = nullptr;
    }
    slots.reset();
}

template <typename Host>
void ReleaseGlassHost(Host& glass) {
    if (!glass) return;
    DetachVisual(glass->host);
    glass.reset();
}

void ResetClockElementReferences() {
    if (g_glassEffectHosts) {
        for (auto& entry : *g_glassEffectHosts) {
            DetachVisual(entry.host);
            entry = {};
        }
        g_glassEffectHosts.reset();
    }
    ReleaseDigitSlots(g_glassDigitSlots);
    ReleaseDigitSlots(g_glassVectorSlots);
    ReleaseGlassHost(g_stackedHourGlass);
    ReleaseGlassHost(g_stackedMinGlass);
    DetachVisual(g_terminalGlowHost);
    if (g_hudGlowHosts) {
        for (auto& host : *g_hudGlowHosts) DetachVisual(host);
    }

    g_hourTextBlock = nullptr;
    g_hourBotTextBlock = nullptr;
    g_minTextBlock = nullptr;
    g_minBotTextBlock = nullptr;
    g_secTextBlock = nullptr;
    g_secBotTextBlock = nullptr;
    g_ampmTextBlock = nullptr;
    g_dateTextBlock = nullptr;

    g_clearlineTimeText = nullptr;
    g_clearlineTimeShadow = nullptr;
    g_clearlineDateText = nullptr;
    g_clearlineDateShadow = nullptr;
    g_clearlineAmPmShadow = nullptr;

    g_glassDateText = nullptr;
    g_glassDateShadow = nullptr;
    g_glassAmPmShadow = nullptr;
    g_glassDWriteCtx.reset();

    g_stackedHourText = nullptr;
    g_stackedHourShadow = nullptr;
    g_stackedMinText = nullptr;
    g_stackedMinShadow = nullptr;
    g_stackedHourPath = nullptr;
    g_stackedMinPath = nullptr;
    g_stackedHourDWrite.reset();
    g_stackedHourMask = nullptr;
    g_stackedMinMask = nullptr;
    g_stackedMinDWrite.reset();

    g_batteryCapsule = nullptr;
    g_batteryIconText = nullptr;
    g_batteryStatusText = nullptr;
    g_hudColon1 = nullptr;
    g_hudColon2 = nullptr;
    g_hudLiveLabel = nullptr;
    g_hudTicks.reset();
    g_hudGlowHosts.reset();
    g_terminalGlowHost = nullptr;
    g_terminalArtText = nullptr;
    g_terminalGlowText = nullptr;
    g_terminalCursorText = nullptr;
    g_terminalPrimaryBrush = nullptr;
    g_terminalGlowBrush = nullptr;
}
}

namespace sound {
constexpr int kWindow = 2048, kRate = 48000;

double Level(int i, int n, double s, double loud) {
    const double wave = 0.55 + 0.25 * sin(i * 0.53 + s * 5.1) + 0.20 * sin(i * 1.91 - s * 8.3);
    const double shape = 0.55 + 0.45 * sin((i + 0.5) / n * 3.14159265358979);
    return std::clamp(loud * wave * shape * 1.25, 0.03, 1.0);
}

void Analyze(const float (&ring)[kWindow], int pos, double& ref, double* out, int n) {
    std::complex<double> x[kWindow];
    double db[64], top = -100;
    for (int k = 0; k < kWindow; k++)
        x[k] = ring[(pos + k) % kWindow] * (0.5 - 0.5 * cos(2 * 3.14159265358979 * k / (kWindow - 1)));
    for (int i = 1, j = 0; i < kWindow; i++) {
        int bit = kWindow >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(x[i], x[j]);
    }
    for (int len = 2; len <= kWindow; len <<= 1) {
        const auto step = std::polar(1.0, -2 * 3.14159265358979 / len);
        for (int i = 0; i < kWindow; i += len) {
            std::complex<double> w = 1;
            for (int k = 0; k < len / 2; k++, w *= step) {
                const auto u = x[i + k], v = x[i + k + len / 2] * w;
                x[i + k] = u + v;
                x[i + k + len / 2] = u - v;
            }
        }
    }
    constexpr double kBin = (double)kRate / kWindow;
    for (int i = 0; i < n; i++) {
        const double lo = 50 * pow(280.0, (double)i / n), hi = 50 * pow(280.0, (i + 1.0) / n);
        const int first = (int)std::lround(lo / kBin), last = std::max(first, (int)std::lround(hi / kBin) - 1);
        double amp = 0;
        for (int k = first; k <= last; k++) amp = std::max(amp, std::abs(x[k]) * 4 / kWindow);
        db[i] = 20 * log10(amp + 1e-9) + 3 * log2(sqrt(lo * hi) / 1000);
        top = std::max(top, db[i]);
    }
    ref = std::max({top, ref - 0.15, -40.0});
    for (int i = 0; i < n; i++) out[i] = std::clamp((db[i] - ref + 36) / 36, 0.0, 1.0);
}

struct PeakMeter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
};
constexpr GUID kPeakMeterId = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

struct Source {
    winrt::com_ptr<IAudioClient> client;
    winrt::com_ptr<IAudioCaptureClient> capture;
    winrt::com_ptr<PeakMeter> meter;
    float ring[kWindow] = {};
    int pos = 0, retry = 0;
    ULONGLONG heard = 0, audible = 0;
    double ref = -40, loud = 0, seconds = 0;
    bool logged = false;

    Source() = default;
    Source(const Source&) = delete;
    ~Source() {
        if (client) client->Stop();
    }

    void Open() {
        winrt::com_ptr<IMMDeviceEnumerator> devices;
        winrt::com_ptr<IMMDevice> speaker;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                      devices.put_void());
        if (SUCCEEDED(hr)) hr = devices->GetDefaultAudioEndpoint(eRender, eMultimedia, speaker.put());
        if (FAILED(hr)) return;
        speaker->Activate(kPeakMeterId, CLSCTX_ALL, nullptr, meter.put_void());
        hr = speaker->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, client.put_void());
        WAVEFORMATEX format{WAVE_FORMAT_IEEE_FLOAT, 2, kRate, kRate * 8, 8, 32, 0};
        if (SUCCEEDED(hr))
            hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK | 0x80000000 | 0x08000000,
                                    2000000, 0, &format, nullptr);
        if (SUCCEEDED(hr)) hr = client->GetService(__uuidof(IAudioCaptureClient), capture.put_void());
        if (SUCCEEDED(hr)) hr = client->Start();
        if (FAILED(hr)) {
            capture = nullptr;
            client = nullptr;
            if (!logged) DiagLog(L"Visualizer: cannot capture audio, using volume only (0x%08X)", (uint32_t)hr);
            logged = true;
        }
    }

    bool Drain() {
        UINT32 packet = 0;
        HRESULT hr;
        while (SUCCEEDED(hr = capture->GetNextPacketSize(&packet)) && packet) {
            BYTE* data = nullptr;
            UINT32 frames = 0;
            DWORD flags = 0;
            if (FAILED(hr = capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
            const float* in = reinterpret_cast<const float*>(data);
            for (UINT32 f = 0; f < frames; f++) {
                ring[pos] = flags & AUDCLNT_BUFFERFLAGS_SILENT ? 0 : (in[2 * f] + in[2 * f + 1]) / 2;
                pos = (pos + 1) % kWindow;
            }
            capture->ReleaseBuffer(frames);
            heard = GetTickCount64();
        }
        return SUCCEEDED(hr);
    }

    void Bands(double* out, int n) {
        seconds += 0.033;
        if (!capture && retry-- <= 0) {
            retry = 150;
            Open();
        }
        if (capture) {
            if (Drain()) {
                if (GetTickCount64() - heard > 120) std::fill(std::begin(ring), std::end(ring), 0.0f);
                if (std::any_of(std::begin(ring), std::end(ring), [](float v) { return fabsf(v) > 0.001f; }))
                    audible = GetTickCount64();
                Analyze(ring, pos, ref, out, n);
                return;
            }
            capture = nullptr;
            client = nullptr;
            retry = 0;
        }
        float peak = 0;
        if (meter && FAILED(meter->GetPeakValue(&peak))) meter = nullptr;
        if (peak > 0.001f) audible = GetTickCount64();
        const double now = sqrt(std::clamp((double)peak, 0.0, 1.0));
        loud += (now - loud) * (now > loud ? 0.6 : 0.12);
        for (int i = 0; i < n; i++) out[i] = Level(i, n, seconds, loud);
    }
};
}

struct PlayerReveal {
    int shown = -1;
    std::chrono::steady_clock::time_point playedAt{};

    void Set(const wuxc::StackPanel& panel, bool playing) {
        const auto now = std::chrono::steady_clock::now();
        if (playing) playedAt = now;
        std::wstring style{winrt::unbox_value_or<winrt::hstring>(panel.Tag(), L"")};
        if (style.empty()) style = g_settings.playerAnimation;
        const bool show = style == L"none" || playing || now - playedAt < std::chrono::seconds(5);
        if (shown == (int)show) return;
        const bool first = shown < 0;
        shown = show;
        try {
            panel.IsHitTestVisible(show);
            wuxh::ElementCompositionPreview::SetIsTranslationEnabled(panel, true);
            auto visual = wuxh::ElementCompositionPreview::GetElementVisual(panel);
            auto compositor = visual.Compositor();
            visual.CenterPoint({(float)panel.ActualWidth() / 2, (float)panel.ActualHeight() / 2, 0});

            const float y = style == L"slide" ? 60.0f : style == L"drop" ? -90.0f : 0.0f;
            const float small = style == L"zoom" ? 0.7f : 1.0f;
            const int ms = first && !show ? 1 : style == L"slide" ? 550 : style == L"zoom" ? 450 : 700;
            const auto smooth = compositor.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
            const auto move = style == L"drop" && show
                                  ? compositor.CreateCubicBezierEasingFunction({0.34f, 1.56f}, {0.64f, 1.0f})
                                  : smooth;

            auto opacity = compositor.CreateScalarKeyFrameAnimation();
            auto offset = compositor.CreateVector3KeyFrameAnimation();
            auto scale = compositor.CreateVector3KeyFrameAnimation();
            if (first) {
                opacity.InsertKeyFrame(0, 0.0f);
                offset.InsertKeyFrame(0, {0, y, 0});
                scale.InsertKeyFrame(0, {small, small, 1});
            }
            opacity.InsertKeyFrame(1, show ? 1.0f : 0.0f, smooth);
            offset.InsertKeyFrame(1, {0, show ? 0.0f : y, 0}, move);
            const float to = show ? 1.0f : small;
            scale.InsertKeyFrame(1, {to, to, 1}, smooth);
            const auto length = std::chrono::milliseconds(ms);
            opacity.Duration(length);
            offset.Duration(length);
            scale.Duration(length);
            visual.StartAnimation(L"Opacity", opacity);
            visual.StartAnimation(L"Translation", offset);
            visual.StartAnimation(L"Scale", scale);
        } catch (winrt::hresult_error const& e) {
            DiagLog(L"Player animation failed (0x%08X)", (uint32_t)e.code());
        }
    }
};

namespace retro {
namespace wmctl = winrt::Windows::Media::Control;
using Manager = wmctl::GlobalSystemMediaTransportControlsSessionManager;
using Session = wmctl::GlobalSystemMediaTransportControlsSession;

constexpr int kParts = 13;
const PCWSTR kPartNames[kParts] = {L"Body", L"Highlight", L"Screen", L"Song title", L"Artist", L"Visualizer bars",
    L"Bar slots", L"Buttons", L"Pressed button", L"Button shadow", L"Button icons", L"Progress bar", L"Progress track"};
using Palette = std::array<uint32_t, kParts>;
constexpr Palette kDefaults = {0xC8C8C8, 0xFFFFFF, 0x111111, 0x00E000, 0x00E000, 0x0000FF, 0x1C1C3A,
    0x9A9A9A, 0x333333, 0x505050, 0x111111, 0x0000FF, 0x111111};

Palette Colors(const std::wstring& text) {
    Palette out = kDefaults;
    size_t start = 0;
    for (int i = 0; i < kParts && start <= text.size(); i++) {
        size_t end = text.find(L',', start);
        if (end == std::wstring::npos) end = text.size();
        if (end - start == 6) out[i] = wcstoul(text.substr(start, 6).c_str(), nullptr, 16);
        start = end + 1;
    }
    return out;
}

std::wstring SetColor(const std::wstring& text, int part, const std::wstring& hex, int count = kParts) {
    std::wstring out;
    size_t start = 0;
    for (int i = 0; i < count; i++) {
        std::wstring value;
        if (start <= text.size()) {
            size_t end = text.find(L',', start);
            if (end == std::wstring::npos) end = text.size();
            value = text.substr(start, end - start);
            start = end + 1;
        }
        if (i) out += L',';
        out += i == part ? hex : value;
    }
    return out.find_first_not_of(L',') == std::wstring::npos ? L"" : out;
}

struct Ui {
    wuxc::StackPanel host{nullptr};
    PlayerReveal reveal;
    Palette colors = kDefaults;
    double barW = 244;
    wuxc::TextBlock title{nullptr}, artist{nullptr};
    wuxs::Rectangle bars[4]{{nullptr}, {nullptr}, {nullptr}, {nullptr}};
    wuxs::Rectangle progress{nullptr};
    sound::Source audio;
    wux::DispatcherTimer timer;
    winrt::event_token tick{};
    double level[4] = {};
    ~Ui() {
        if (tick) {
            timer.Stop();
            timer.Tick(tick);
        }
    }
    wuxc::Border play{nullptr};
    wf::IAsyncOperation<Manager> request{nullptr};
    wf::IAsyncOperation<wmctl::GlobalSystemMediaTransportControlsSessionMediaProperties> props{nullptr};
    Manager manager{nullptr};
    std::shared_ptr<Session> session = std::make_shared<Session>(nullptr);
    bool failed = false;
};

wuxm::SolidColorBrush Brush(uint32_t rgb) {
    return wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255));
}

void Place(const wuxc::Canvas& canvas, const wux::FrameworkElement& el, double x, double y, double w, double h) {
    el.Width(w);
    el.Height(h);
    wuxc::Canvas::SetLeft(el, x);
    wuxc::Canvas::SetTop(el, y);
    canvas.Children().Append(el);
}

wuxs::Rectangle Box(const wuxc::Canvas& canvas, uint32_t rgb, double x, double y, double w, double h) {
    wuxs::Rectangle r;
    r.Fill(Brush(rgb));
    Place(canvas, r, x, y, w, h);
    return r;
}

wuxc::TextBlock Label(const wuxc::Canvas& canvas, uint32_t rgb, double size, double y) {
    wuxc::TextBlock t;
    t.FontFamily(wuxm::FontFamily(L"Consolas"));
    t.FontSize(size);
    t.Foreground(Brush(rgb));
    t.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    Place(canvas, t, 36, y, 170, size * 1.35);
    return t;
}

std::shared_ptr<Ui> Build(const wuxc::StackPanel& panel, double px, const std::wstring& colors, bool sharp,
                          const PlayerTune& tune) {
    auto ui = std::make_shared<Ui>();
    ui->colors = Colors(colors);
    const Palette& c = ui->colors;
    wuxc::Canvas canvas;
    canvas.Width(300);
    canvas.Height(176);

    wuxc::Border body;
    body.Background(Brush(c[0]));
    body.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(sharp ? 0 : 22));
    Place(canvas, body, 0, 0, 300, 176);

    for (auto screen : {Box(canvas, c[1], 26, 16, 250, 68), Box(canvas, c[2], 24, 14, 250, 68)}) {
        screen.RadiusX(sharp ? 0 : 10);
        screen.RadiusY(sharp ? 0 : 10);
    }
    ui->title = Label(canvas, c[3], 19, 24);
    ui->artist = Label(canvas, c[4], 11, 50);
    for (int i = 0; i < 4; i++) {
        Box(canvas, c[6], 212 + i * 14, 26, 10, 44);
        ui->bars[i] = Box(canvas, c[5], 212 + i * 14, 26, 10, 44);
        auto visual = wuxh::ElementCompositionPreview::GetElementVisual(ui->bars[i]);
        visual.CenterPoint({0.0f, 44.0f, 0.0f});
        visual.Scale({1.0f, 0.09f, 1.0f});
    }

    PCWSTR glyphs[] = {L"\uE768", L"\uE769", L"\uE71A", L"\uE892", L"\uE893"};
    for (int i = 0; i < 5; i++) {
        Box(canvas, c[1], 24 + i * 50, 94, 48, 30);
        wuxc::Border button;
        button.Background(Brush(c[7]));
        button.BorderBrush(Brush(c[9]));
        button.BorderThickness({0, 0, 2, 2});
        button.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(sharp ? 0 : 7));
        wuxc::TextBlock icon;
        icon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
        icon.FontSize(11 * tune.Buttons());
        icon.Text(glyphs[i]);
        icon.Foreground(Brush(c[10]));
        icon.HorizontalAlignment(wux::HorizontalAlignment::Center);
        icon.VerticalAlignment(wux::VerticalAlignment::Center);
        button.Child(icon);
        auto session = ui->session;
        button.PointerPressed([session, i](auto&&, auto&& e) {
            e.Handled(true);
            try {
                auto s = *session;
                if (!s) return;
                if (i == 0) s.TryPlayAsync();
                else if (i == 1) s.TryPauseAsync();
                else if (i == 2) s.TryStopAsync();
                else if (i == 3) s.TrySkipPreviousAsync();
                else s.TrySkipNextAsync();
            } catch (...) {
            }
        });
        button.Tapped([](auto&&, auto&& e) { e.Handled(true); });
        Place(canvas, button, 24 + i * 50, 94, 47, 29);
        if (i == 0) ui->play = button;
    }

    const double barW = 250 * std::min(1.0, tune.Length()), barH = 18 * tune.Thick(), barX = 24 + (250 - barW) / 2;
    Box(canvas, c[1], barX + 2, 137, barW, barH);
    Box(canvas, c[12], barX, 135, barW, barH);
    ui->progress = Box(canvas, c[11], barX + 3, 138, 0, barH - 6);
    ui->barW = barW - 6;

    wuxc::Viewbox view;
    view.Width(px * 9);
    view.Child(canvas);
    panel.Children().Clear();
    panel.Children().Append(view);

    std::weak_ptr<Ui> weak = ui;
    ui->timer.Interval(std::chrono::milliseconds(33));
    ui->tick = ui->timer.Tick([weak](auto&&, auto&&) {
        auto self = weak.lock();
        if (!self) return;
        try {
            double now[4];
            self->audio.Bands(now, 4);
            for (int i = 0; i < 4; i++) {
                double& v = self->level[i];
                v += (now[i] - v) * (now[i] > v ? 0.8 : 0.3);
                wuxh::ElementCompositionPreview::GetElementVisual(self->bars[i])
                    .Scale({1.0f, (float)(0.09 + 0.91 * v), 1.0f});
            }
        } catch (winrt::hresult_error const&) {
            self->timer.Stop();
        }
    });
    ui->timer.Start();
    return ui;
}

void Feedback(const wuxc::Border& area) {
    wuxm::SolidColorBrush glow(winrt::Windows::UI::ColorHelper::FromArgb(255, 255, 255, 255));
    glow.Opacity(0.01);
    area.Background(glow);
    area.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(std::min(area.Width(), area.Height()) / 2));
    wux::BrushTransition fade;
    fade.Duration(std::chrono::milliseconds(120));
    try {
        area.BackgroundTransition(fade);
    } catch (...) {
    }
    auto level = [](double to) {
        return [to](auto&& sender, auto&&) {
            try {
                auto box = sender.template as<wuxc::Border>();
                wuxm::SolidColorBrush next(winrt::Windows::UI::ColorHelper::FromArgb(255, 255, 255, 255));
                next.Opacity(to);
                box.Background(next);
            } catch (...) {
            }
        };
    };
    area.ManipulationMode(wux::Input::ManipulationModes::None);
    area.PointerEntered(level(0.14));
    area.PointerPressed(level(0.32));
    area.PointerReleased(level(0.14));
    area.PointerExited(level(0.01));
    area.PointerCanceled(level(0.01));
    area.PointerCaptureLost(level(0.01));
}

void DragLine(const wuxc::Border& area, double width, std::function<void(double, int)> move) {
    auto drag = std::make_shared<std::pair<bool, double>>(false, 0.0);
    auto call = std::make_shared<std::function<void(double, int)>>(std::move(move));
    auto read = [width, drag](auto&& sender, auto&& e) {
        const auto element = sender.template as<wux::UIElement>();
        drag->second = Clamp01(e.GetCurrentPoint(element).Position().X / width);
    };
    area.ManipulationMode(wux::Input::ManipulationModes::None);
    area.PointerPressed([drag, call, read](auto&& sender, auto&& e) {
        e.Handled(true);
        try {
            drag->first = sender.template as<wux::UIElement>().CapturePointer(e.Pointer());
            read(sender, e);
            (*call)(drag->second, drag->first ? 0 : 1);
        } catch (...) {
        }
    });
    area.PointerMoved([drag, call, read](auto&& sender, auto&& e) {
        if (!drag->first) return;
        e.Handled(true);
        try {
            read(sender, e);
            (*call)(drag->second, 0);
        } catch (...) {
        }
    });
    area.PointerReleased([drag, call, read](auto&& sender, auto&& e) {
        e.Handled(true);
        if (!drag->first) return;
        drag->first = false;
        try {
            read(sender, e);
            (*call)(drag->second, 1);
            sender.template as<wux::UIElement>().ReleasePointerCaptures();
        } catch (...) {
        }
    });
    auto cancel = [drag, call](auto&&, auto&&) {
        if (!drag->first) return;
        drag->first = false;
        try {
            (*call)(drag->second, -1);
        } catch (...) {
        }
    };
    area.PointerCanceled(cancel);
    area.PointerCaptureLost(cancel);
    area.Tapped([](auto&&, auto&& e) { e.Handled(true); });
}

void Seek(const Session& s, double to) {
    if (!s) return;
    const auto t = s.GetTimelineProperties();
    s.TryChangePlaybackPositionAsync(t.StartTime().count() + (int64_t)((t.EndTime() - t.StartTime()).count() * to));
}

void Show(const wuxc::StackPanel& panel, std::shared_ptr<clockkit::ArtState>& state, double px,
          const std::wstring& colors, bool sharp, const PlayerTune& tune) {
    if (!state) state = std::make_shared<clockkit::ArtState>();
    const bool built = !state->retro;
    if (built) state->retro = Build(panel, px, colors, sharp, tune);
    Ui& ui = *static_cast<Ui*>(state->retro.get());
    if (built) ui.reveal.Set(panel, false);
    if (ui.failed) return;

    bool playing = false;
    double done = 0;
    try {
        if (!ui.manager) {
            if (!ui.request) ui.request = Manager::RequestAsync();
            if (ui.request.Status() == wf::AsyncStatus::Started) return;
            ui.manager = ui.request.GetResults();
        }
        *ui.session = ui.manager.GetCurrentSession();
        Session s = *ui.session;
        if (!s) {
            ui.title.Text(L"NO MUSIC");
            ui.artist.Text(L"");
            ui.props = nullptr;
        } else {
            if (!ui.props) ui.props = s.TryGetMediaPropertiesAsync();
            if (ui.props.Status() != wf::AsyncStatus::Started) {
                if (ui.props.Status() == wf::AsyncStatus::Completed) {
                    if (auto p = ui.props.GetResults()) {
                        std::wstring title = p.Title().c_str(), artist = p.Artist().c_str();
                        for (auto& c : title) c = (wchar_t)towupper(c);
                        for (auto& c : artist) c = (wchar_t)towupper(c);
                        ui.title.Text(title);
                        ui.artist.Text(artist);
                    }
                }
                ui.props = nullptr;
            }
            playing = s.GetPlaybackInfo().PlaybackStatus() ==
                      wmctl::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            auto t = s.GetTimelineProperties();
            auto length = t.EndTime() - t.StartTime();
            auto at = t.Position() - t.StartTime();
            if (playing) at += std::chrono::duration_cast<wf::TimeSpan>(winrt::clock::now() - t.LastUpdatedTime());
            if (length.count() > 0) done = Clamp01((double)at.count() / length.count());
        }
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Retro player: %s (0x%08X)", e.message().c_str(), (uint32_t)e.code());
        if (!ui.manager) {
            ui.failed = true;
            ui.title.Text(L"NO ACCESS");
            ui.artist.Text(L"SEE WINDHAWK LOG");
            ui.reveal.Set(panel, true);
        }
        ui.props = nullptr;
        return;
    }

    ui.progress.Width(ui.barW * done);
    ui.play.Background(Brush(ui.colors[playing ? 8 : 7]));
    ui.reveal.Set(panel, playing);
}
}

namespace lyricsw {
namespace wmctl = winrt::Windows::Media::Control;
namespace wdj = winrt::Windows::Data::Json;
namespace wwh = winrt::Windows::Web::Http;

constexpr int kParts = 9;
constexpr uint32_t kNone = 0x01000000;
const PCWSTR kPartNames[kParts] = {L"Current lyric", L"Next lyric", L"Artist", L"Song title", L"Time",
    L"Progress bar", L"Progress track", L"Buttons", L"Card background"};
using Palette = std::array<uint32_t, kParts>;
constexpr Palette kDefaults = {0xFFFFFF, 0xC9DCF5, 0xE4EEFC, 0xFFFFFF, 0xE4EEFC, 0xFFFFFF, 0x7F9FD0, 0xFFFFFF, kNone};
constexpr double kLine = 62;
constexpr double kBoxes[kParts][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {166, 22, 420, 26}, {166, 50, 434, 40},
    {20, 123, 560, 22}, {70, 131, 460, 6}, {70, 131, 460, 6}, {230, 158, 140, 34}, {0, 0, 0, 0}};

constexpr int kLyricsBits = 1;
constexpr int kPlayerBits = 0x2FC;
double StageHeight(int lines, int hidden) { return hidden & kLyricsBits ? 0 : lines * kLine + 4; }
double TotalHeight(int lines, int hidden, const PlayerTune& tune) {
    const double total = StageHeight(lines, hidden) +
                         ((hidden & kPlayerBits) == kPlayerBits ? 0 : LayoutPlayer(0, tune).height);
    return total > 0 ? total : 200;
}
int Before(int lines) { return lines >= 3 ? 1 : 0; }

uint32_t Mix(uint32_t a, uint32_t b, double t) {
    uint32_t out = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        const double x = (a >> shift) & 255, y = (b >> shift) & 255;
        out |= (uint32_t)(x + (y - x) * t + 0.5) << shift;
    }
    return out;
}

Palette Tint(Palette own, uint32_t base) {
    const double white[kParts - 1] = {0.35, 0.7, 0.6, 0.35, 0.7, 0.25, 0.0, 0.6};
    for (int i = 0; i < kParts - 1; i++) own[i] = Mix(base, 0xFFFFFF, white[i]);
    own[6] = Mix(base, 0x000000, 0.35);
    if (own[8] != kNone) own[8] = Mix(base, 0x000000, 0.65);
    return own;
}

uint32_t Dominant(const uint8_t* bgra, size_t pixels) {
    double sum[3] = {}, total = 0;
    for (size_t i = 0; i < pixels; i++) {
        const uint8_t* p = bgra + i * 4;
        const int high = (std::max)({p[0], p[1], p[2]}), low = (std::min)({p[0], p[1], p[2]});
        const double weight = 1 + (high - low) * (high - low) / 256.0;
        for (int c = 0; c < 3; c++) sum[c] += p[c] * weight;
        total += weight;
    }
    if (total <= 0) return 0x808080;
    return ((uint32_t)(sum[2] / total) << 16) | ((uint32_t)(sum[1] / total) << 8) | (uint32_t)(sum[0] / total);
}

Palette Colors(const std::wstring& text) {
    Palette out = kDefaults;
    size_t start = 0;
    for (int i = 0; i < kParts && start <= text.size(); i++) {
        size_t end = text.find(L',', start);
        if (end == std::wstring::npos) end = text.size();
        if (end - start == 6) out[i] = wcstoul(text.substr(start, 6).c_str(), nullptr, 16);
        start = end + 1;
    }
    return out;
}

std::wstring Trimmed(std::wstring s) {
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    return s;
}

std::wstring CleanTitle(std::wstring t) {
    const PCWSTR junk[] = {L"official", L"video", L"audio", L"lyric", L"visuali", L"remaster", L"feat", L"ft.", L"hd", L"4k"};
    size_t from = 0;
    while (from < t.size()) {
        const size_t open = t.find_first_of(L"([", from);
        if (open == std::wstring::npos) break;
        const size_t close = t.find(t[open] == L'(' ? L')' : L']', open);
        if (close == std::wstring::npos) break;
        std::wstring inside = t.substr(open + 1, close - open - 1);
        for (auto& c : inside) c = (wchar_t)towlower(c);
        bool drop = false;
        for (auto j : junk) drop = drop || inside.find(j) != std::wstring::npos;
        if (drop) t.erase(open, close - open + 1);
        else from = close + 1;
    }
    return Trimmed(t);
}

using Lines = std::vector<std::pair<double, std::wstring>>;
namespace wuc = winrt::Windows::UI::Composition;

struct Word {
    wuxm::SolidColorBrush brush{nullptr};
    double start = 0;
    double length = 1;
};

struct Row {
    wuxc::TextBlock text{nullptr};
    std::vector<Word> words;
    double y = 0;
    double height = 0;
};

Lines ParseLrc(const std::wstring& lrc) {
    Lines out;
    size_t at = 0;
    while (at < lrc.size()) {
        size_t end = lrc.find(L'\n', at);
        if (end == std::wstring::npos) end = lrc.size();
        const std::wstring line = lrc.substr(at, end - at);
        at = end + 1;
        const size_t close = line.find(L']');
        int minutes = 0;
        double seconds = 0;
        if (close == std::wstring::npos || swscanf(line.c_str(), L"[%d:%lf", &minutes, &seconds) != 2) continue;
        out.push_back({minutes * 60 + seconds, Trimmed(line.substr(close + 1))});
    }
    return out;
}

struct SongData {
    wf::IAsyncOperation<retro::Manager> request{nullptr};
    retro::Manager manager{nullptr};
    wf::IAsyncOperation<wmctl::GlobalSystemMediaTransportControlsSessionMediaProperties> props{nullptr};
    wwh::HttpClient http{nullptr};
    winrt::Windows::Foundation::IAsyncOperationWithProgress<winrt::hstring, wwh::HttpProgress> fetch{nullptr};
    std::vector<std::pair<std::wstring, std::wstring>> tries;
    size_t nextTry = 0;
    std::wstring key;
    Lines lines;
    double songLength = 0;
    bool searching = false;
    bool rebuild = false;
    bool playing = false;
    double position = 0;
    std::chrono::steady_clock::time_point stamp{};
};

struct Ui : SongData {
    wuxc::StackPanel host{nullptr};
    PlayerReveal reveal;
    double barW = 460;
    std::chrono::steady_clock::time_point holdUntil{};
    wuxc::Canvas playIcon{nullptr}, pauseIcon{nullptr};
    wux::DispatcherTimer timer;
    winrt::event_token tick{};
    wuxc::TextBlock current{nullptr}, artist{nullptr}, title{nullptr}, at{nullptr}, length{nullptr}, play{nullptr};
    wuxs::Rectangle progress{nullptr};
    wuxm::ImageBrush art;
    std::shared_ptr<retro::Session> session = std::make_shared<retro::Session>(nullptr);
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> thumb{nullptr};
    wuxc::Canvas stage{nullptr};
    int count = 4;
    Palette own = kDefaults;
    bool fromAlbum = false;
    int recheck = 0;
    std::vector<std::pair<wuxm::SolidColorBrush, int>> paint;
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> colorStream{nullptr};
    wf::IAsyncOperation<winrt::Windows::Graphics::Imaging::BitmapDecoder> decoder{nullptr};
    wf::IAsyncOperation<winrt::Windows::Graphics::Imaging::PixelDataProvider> pixels{nullptr};
    std::vector<Row> rows;
    Palette colors = kDefaults;
    int active = -2;
    int frame = 0;
    bool gone = false;
    std::chrono::steady_clock::time_point foundAt{};

    ~Ui() {
        try {
            timer.Stop();
            timer.Tick(tick);
            if (fetch) fetch.Cancel();
        } catch (...) {
        }
    }
};

void PickLines(SongData& ui, const winrt::hstring& body) {
    wdj::JsonArray hits{nullptr};
    if (!wdj::JsonArray::TryParse(body, hits)) return;
    for (uint32_t i = 0; i < hits.Size(); i++) {
        auto hit = hits.GetObjectAt(i);
        auto synced = hit.GetNamedValue(L"syncedLyrics", wdj::JsonValue::CreateNullValue());
        if (synced.ValueType() != wdj::JsonValueType::String) continue;
        const double duration = hit.GetNamedNumber(L"duration", 0);
        if (ui.songLength > 0 && duration > 0 && std::fabs(duration - ui.songLength) > 20) continue;
        ui.lines = ParseLrc(synced.GetString().c_str());
        ui.rebuild = true;
        return;
    }
}

void StepSearch(SongData& ui) {
    if (ui.fetch) {
        if (ui.fetch.Status() == wf::AsyncStatus::Started) return;
        if (ui.fetch.Status() == wf::AsyncStatus::Completed) PickLines(ui, ui.fetch.GetResults());
        else DiagLog(L"Lyrics: request failed (0x%08X)", (uint32_t)ui.fetch.ErrorCode());
        ui.fetch = nullptr;
    }
    if (!ui.lines.empty() || ui.nextTry >= ui.tries.size()) {
        ui.searching = false;
        return;
    }
    const auto [track, by] = ui.tries[ui.nextTry++];
    std::wstring url = L"https://lrclib.net/api/search?track_name=";
    url += wf::Uri::EscapeComponent(track).c_str();
    if (!by.empty()) url += std::wstring(L"&artist_name=") + wf::Uri::EscapeComponent(by).c_str();
    if (!ui.http) {
        ui.http = wwh::HttpClient();
        ui.http.DefaultRequestHeaders().TryAppendWithoutValidation(L"User-Agent", L"custom-lockscreen-widget (Windhawk mod)");
    }
    ui.fetch = ui.http.GetStringAsync(wf::Uri(url));
}

void NewSong(SongData& ui, const std::wstring& title, std::wstring artist) {
    ui.lines.clear();
    ui.rebuild = true;
    ui.tries.clear();
    ui.nextTry = 0;
    if (ui.fetch) ui.fetch.Cancel();
    ui.fetch = nullptr;
    if (artist.size() > 8 && artist.compare(artist.size() - 8, 8, L" - Topic") == 0) artist.resize(artist.size() - 8);
    const std::wstring clean = CleanTitle(title);
    const size_t dash = clean.find(L" - ");
    if (dash != std::wstring::npos) ui.tries.push_back({clean.substr(dash + 3), clean.substr(0, dash)});
    ui.tries.push_back({clean, artist});
    ui.searching = !clean.empty();
}

std::wstring Time(double seconds) {
    const int s = (int)std::fmax(0.0, seconds);
    WCHAR out[16];
    wsprintfW(out, L"%02d:%02d", s / 60, s % 60);
    return out;
}

winrt::Windows::UI::Color Argb(uint32_t rgb) {
    return wu::ColorHelper::FromArgb(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

void BuildRows(Ui& ui) {
    ui.rebuild = false;
    ui.active = -2;
    ui.rows.clear();
    ui.stage.Children().Clear();
    double y = 0;
    for (size_t i = 0; i < ui.lines.size(); i++) {
        const std::wstring line = ui.lines[i].second.empty() ? L"\u266A" : ui.lines[i].second;
        const double start = ui.lines[i].first;
        const double gap = i + 1 < ui.lines.size() ? ui.lines[i + 1].first - start : 4.0;
        const double sung = std::fmax(0.2, std::fmin(gap, line.size() * 0.085 + 0.4));
        Row row;
        row.text = wuxc::TextBlock();
        row.text.Width(560);
        row.text.FontSize(28);
        row.text.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        row.text.TextWrapping(wux::TextWrapping::Wrap);
        row.text.TextAlignment(wux::TextAlignment::Center);
        size_t from = 0;
        while (from < line.size()) {
            size_t to = line.find(L' ', from);
            to = to == std::wstring::npos ? line.size() : to + 1;
            Word word;
            word.brush = wuxm::SolidColorBrush(Argb(ui.colors[1]));
            word.start = start + sung * from / line.size();
            word.length = sung * (to - from) / line.size();
            wux::Documents::Run run;
            run.Text(line.substr(from, to - from));
            run.Foreground(word.brush);
            row.text.Inlines().Append(run);
            row.words.push_back(word);
            from = to;
        }
        row.text.Measure({560.0f, 4000.0f});
        row.height = std::fmax(38.0, (double)row.text.DesiredSize().Height);
        row.y = y;
        y += row.height + 16;
        wuxh::ElementCompositionPreview::SetIsTranslationEnabled(row.text, true);
        row.text.Opacity(0);
        ui.stage.Children().Append(row.text);
        wuxc::Canvas::SetLeft(row.text, 20);
        ui.rows.push_back(std::move(row));
    }
}

void Glide(Ui& ui, int active) {
    const bool first = ui.active == -2;
    ui.active = active;
    if (ui.rows.empty()) return;
    const int focus = active < 0 ? 0 : active;
    const double shift = Before(ui.count) * kLine + 8 - ui.rows[focus].y;
    const int first_line = focus - Before(ui.count);
    for (int i = 0; i < (int)ui.rows.size(); i++) {
        Row& row = ui.rows[i];
        const float y = (float)(row.y + shift);
        const bool shown = i == focus || (i >= first_line && i < first_line + ui.count &&
                                          y + row.height <= ui.count * kLine + 4);
        const float opacity = !shown ? 0.0f : i == active ? 1.0f : std::abs(i - focus) <= 1 ? 0.5f : 0.3f;
        row.text.Opacity(1);
        auto visual = wuxh::ElementCompositionPreview::GetElementVisual(row.text);
        if (first) {
            visual.Properties().InsertVector3(L"Translation", {0.0f, y, 0.0f});
            visual.Opacity(opacity);
        } else {
            auto compositor = visual.Compositor();
            auto ease = compositor.CreateCubicBezierEasingFunction({0.22f, 0.9f}, {0.25f, 1.0f});
            const int order = (std::max)(0, (std::min)(i - focus + 2, 6));
            auto move = compositor.CreateScalarKeyFrameAnimation();
            move.InsertKeyFrame(1.0f, y, ease);
            move.Duration(std::chrono::milliseconds(750));
            move.DelayTime(std::chrono::milliseconds(order * 40));
            visual.StartAnimation(L"Translation.Y", move);
            auto fade = compositor.CreateScalarKeyFrameAnimation();
            fade.InsertKeyFrame(1.0f, opacity, ease);
            fade.Duration(std::chrono::milliseconds(500));
            visual.StartAnimation(L"Opacity", fade);
        }
        for (Word& word : row.words) {
            word.brush.Color(Argb(ui.colors[i == active ? 0 : 1]));
            word.brush.Opacity(i == active ? 0.35 : 1.0);
        }
    }
}

void ApplyColors(Ui& ui, const Palette& colors) {
    ui.colors = colors;
    for (auto& [brush, part] : ui.paint) brush.Color(Argb(colors[part]));
    ui.rebuild = true;
}

void StepColors(Ui& ui) {
    namespace wgi = winrt::Windows::Graphics::Imaging;
    if (ui.colorStream && ui.colorStream.Status() != wf::AsyncStatus::Started) {
        if (ui.colorStream.Status() == wf::AsyncStatus::Completed)
            ui.decoder = wgi::BitmapDecoder::CreateAsync(ui.colorStream.GetResults());
        ui.colorStream = nullptr;
    }
    if (ui.decoder && ui.decoder.Status() != wf::AsyncStatus::Started) {
        if (ui.decoder.Status() == wf::AsyncStatus::Completed) {
            wgi::BitmapTransform small;
            small.ScaledWidth(16);
            small.ScaledHeight(16);
            ui.pixels = ui.decoder.GetResults().GetPixelDataAsync(
                wgi::BitmapPixelFormat::Bgra8, wgi::BitmapAlphaMode::Ignore, small,
                wgi::ExifOrientationMode::IgnoreExifOrientation, wgi::ColorManagementMode::DoNotColorManage);
        }
        ui.decoder = nullptr;
    }
    if (ui.pixels && ui.pixels.Status() != wf::AsyncStatus::Started) {
        if (ui.pixels.Status() == wf::AsyncStatus::Completed) {
            auto data = ui.pixels.GetResults().DetachPixelData();
            ApplyColors(ui, Tint(ui.own, Dominant(data.data(), data.size() / 4)));
        }
        ui.pixels = nullptr;
    }
}

void Swipe(const wux::UIElement& element, bool gone) {
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(element);
    auto compositor = visual.Compositor();
    auto ease = compositor.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
    auto move = compositor.CreateScalarKeyFrameAnimation();
    move.InsertKeyFrame(1.0f, gone ? 60.0f : 0.0f, ease);
    move.Duration(std::chrono::milliseconds(650));
    visual.StartAnimation(L"Translation.Y", move);
    auto fade = compositor.CreateScalarKeyFrameAnimation();
    fade.InsertKeyFrame(1.0f, gone ? 0.0f : 1.0f, ease);
    fade.Duration(std::chrono::milliseconds(550));
    visual.StartAnimation(L"Opacity", fade);
}

void AutoHide(Ui& ui) {
    const auto now = std::chrono::steady_clock::now();
    if (ui.searching || !ui.lines.empty()) ui.foundAt = now;
    const bool gone = now - ui.foundAt > std::chrono::milliseconds(1200);
    if (gone == ui.gone) return;
    ui.gone = gone;
    Swipe(ui.stage, gone);
    Swipe(ui.current, gone);
}

void Animate(Ui& ui) {
    AutoHide(ui);
    double position = ui.position;
    if (ui.playing) position += std::chrono::duration<double>(std::chrono::steady_clock::now() - ui.stamp).count();
    if (ui.songLength > 0) {
        position = std::fmin(position, ui.songLength);
        ui.progress.Width(ui.barW * Clamp01(position / ui.songLength));
    }
    if (ui.rebuild) BuildRows(ui);
    int active = -1;
    while (active + 1 < (int)ui.lines.size() && ui.lines[active + 1].first <= position) active++;
    if (active != ui.active) Glide(ui, active);
    if (active < 0 || active >= (int)ui.rows.size()) return;
    for (Word& word : ui.rows[active].words) {
        const double t = Clamp01((position - word.start) / std::fmax(0.05, word.length));
        word.brush.Opacity(0.35 + 0.65 * t * t * (3 - 2 * t));
    }
}

void Update(Ui& ui) {
    try {
        if (!ui.manager) {
            if (!ui.request) ui.request = retro::Manager::RequestAsync();
            if (ui.request.Status() != wf::AsyncStatus::Completed) return;
            ui.manager = ui.request.GetResults();
        }
        *ui.session = ui.manager.GetCurrentSession();
        retro::Session s = *ui.session;
        if (!s) {
            ui.playing = false;
            ui.searching = false;
            if (!ui.lines.empty()) {
                ui.lines.clear();
                ui.rebuild = true;
                ui.key.clear();
            }
            ui.current.Text(L"No music");
            return;
        }
        auto t = s.GetTimelineProperties();
        const bool playing = s.GetPlaybackInfo().PlaybackStatus() ==
                             wmctl::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        auto seconds = [](wf::TimeSpan span) { return std::chrono::duration<double>(span).count(); };
        ui.songLength = seconds(t.EndTime() - t.StartTime());
        double position = seconds(t.Position() - t.StartTime());
        if (playing) position += seconds(std::chrono::duration_cast<wf::TimeSpan>(winrt::clock::now() - t.LastUpdatedTime()));
        if (ui.songLength > 0) position = std::fmin(position, ui.songLength);

        if (!ui.props) ui.props = s.TryGetMediaPropertiesAsync();
        if (ui.props.Status() != wf::AsyncStatus::Started) {
            if (ui.props.Status() == wf::AsyncStatus::Completed) {
                if (auto p = ui.props.GetResults()) {
                    const std::wstring title = p.Title().c_str(), artist = p.Artist().c_str();
                    if (artist + L'\x1f' + title != ui.key) {
                        ui.key = artist + L'\x1f' + title;
                        ui.title.Text(title);
                        ui.artist.Text(artist);
                        ui.art.ImageSource(nullptr);
                        ui.thumb = nullptr;
                        ui.colorStream = nullptr;
                        ui.decoder = nullptr;
                        ui.pixels = nullptr;
                        if (ui.fromAlbum) ApplyColors(ui, ui.own);
                        if (auto reference = p.Thumbnail()) {
                            ui.thumb = reference.OpenReadAsync();
                            if (ui.fromAlbum) ui.colorStream = reference.OpenReadAsync();
                        }
                        NewSong(ui, title, artist);
                        ui.recheck = 30;
                    } else if (ui.recheck > 0 && (--ui.recheck == 20 || ui.recheck == 0)) {
                        ui.colorStream = nullptr;
                        ui.decoder = nullptr;
                        ui.pixels = nullptr;
                        if (auto reference = p.Thumbnail()) {
                            ui.thumb = reference.OpenReadAsync();
                            if (ui.fromAlbum) ui.colorStream = reference.OpenReadAsync();
                        }
                    }
                }
            }
            ui.props = nullptr;
        }
        if (ui.thumb && ui.thumb.Status() != wf::AsyncStatus::Started) {
            if (ui.thumb.Status() == wf::AsyncStatus::Completed) {
                wuxm::Imaging::BitmapImage image;
                image.SetSourceAsync(ui.thumb.GetResults());
                ui.art.ImageSource(image);
            }
            ui.thumb = nullptr;
        }
        StepColors(ui);
        if (ui.searching) StepSearch(ui);

        if (std::chrono::steady_clock::now() < ui.holdUntil) position = ui.position;
        ui.position = position;
        ui.playing = playing;
        ui.stamp = std::chrono::steady_clock::now();
        ui.current.Text(!ui.lines.empty() ? L"" : ui.searching ? L"Looking for lyrics..." : L"No synced lyrics");
        ui.at.Text(Time(position));
        ui.length.Text(Time(ui.songLength));
        if (ui.play) ui.play.Text(playing ? L"\uE769" : L"\uE768");
        if (ui.playIcon && ui.pauseIcon) {
            ui.playIcon.Visibility(playing ? wux::Visibility::Collapsed : wux::Visibility::Visible);
            ui.pauseIcon.Visibility(playing ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        }
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Lyrics widget: %s (0x%08X)", e.message().c_str(), (uint32_t)e.code());
        ui.props = nullptr;
        ui.thumb = nullptr;
        ui.colorStream = nullptr;
        ui.decoder = nullptr;
        ui.pixels = nullptr;
        ui.fetch = nullptr;
    }
}

wuxc::TextBlock Text(const wuxc::Canvas& canvas, uint32_t rgb, double size, double x, double y, double w,
                     wux::TextAlignment align = wux::TextAlignment::Left) {
    wuxc::TextBlock t;
    t.FontSize(size);
    t.Foreground(retro::Brush(rgb));
    t.TextAlignment(align);
    t.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    retro::Place(canvas, t, x, y, w, size * 1.4);
    return t;
}

std::shared_ptr<Ui> Build(const wuxc::StackPanel& panel, double px, const std::wstring& colors, bool sharp,
                          int lines, const std::wstring& autoColor, int hidden, const PlayerTune& tune) {
    auto ui = std::make_shared<Ui>();
    ui->own = Colors(colors);
    ui->count = lines;
    ui->fromAlbum = autoColor == L"album";
    const Palette c = ui->own;
    const double height = TotalHeight(lines, hidden, tune), top = StageHeight(lines, hidden);
    const PlayerLayout at = LayoutPlayer(top, tune);
    ui->barW = at.barW;
    const double round = sharp ? 0 : 18;
    wuxc::Canvas canvas;
    canvas.Width(600);
    canvas.Height(height);
    if (c[8] != kNone) {
        wuxc::Border card;
        card.Background(retro::Brush(c[8]));
        card.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(round));
        ui->paint.push_back({card.Background().as<wuxm::SolidColorBrush>(), 8});
        retro::Place(canvas, card, 0, 0, 600, height);
        if (hidden & (1 << 8)) card.Visibility(wux::Visibility::Collapsed);
    }
    ui->colors = c;
    ui->stage = wuxc::Canvas();
    wuxm::RectangleGeometry clip;
    clip.Rect({0, 0, 600, (float)top});
    ui->stage.Clip(clip);
    retro::Place(canvas, ui->stage, 0, 0, 600, top);
    ui->current = Text(canvas, c[0], 28, 0, Before(lines) * kLine + 8, 600, wux::TextAlignment::Center);
    wuxc::Border art;
    ui->art.Stretch(wuxm::Stretch::UniformToFill);
    art.Background(ui->art);
    art.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(round / 1.5));
    retro::Place(canvas, art, 60, at.artY, at.art, at.art);
    if (hidden & (1 << 9)) art.Visibility(wux::Visibility::Collapsed);
    ui->artist = Text(canvas, c[2], 18, at.textX, at.artistY, 586 - at.textX);
    ui->title = Text(canvas, c[3], 27, at.textX, at.titleY, 600 - at.textX);
    ui->at = Text(canvas, c[4], at.numSize, at.atX, at.numY, at.numW);
    ui->length = Text(canvas, c[4], at.numSize, at.lenX, at.numY, at.numW);
    auto track = retro::Box(canvas, c[6], at.barX, at.barY, at.barW, at.barH);
    ui->progress = retro::Box(canvas, c[5], at.barX, at.barY, 0, at.barH);
    for (auto bar : {track, ui->progress}) {
        bar.RadiusX(sharp ? 0 : at.barH / 2);
        bar.RadiusY(sharp ? 0 : at.barH / 2);
    }
    PCWSTR glyphs[] = {L"\uE892", L"\uE768", L"\uE893"};
    for (int i = 0; i < 3; i++) {
        wuxc::Border button;
        button.Background(retro::Brush(0));
        button.Background().Opacity(0.01);
        if (!tune.style) {
            wuxc::TextBlock icon;
            icon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
            icon.FontSize(18 * tune.Buttons());
            icon.Text(glyphs[i]);
            icon.Foreground(retro::Brush(c[7]));
            icon.HorizontalAlignment(wux::HorizontalAlignment::Center);
            icon.VerticalAlignment(wux::VerticalAlignment::Center);
            button.Child(icon);
            if (i == 1) ui->play = icon;
            ui->paint.push_back({icon.Foreground().as<wuxm::SolidColorBrush>(), 7});
        } else {
            const bool main = i == 1;
            const double b = tune.Buttons(), w = at.btnW, h = at.btnH;
            wuxc::Canvas holder;
            holder.Width(w);
            holder.Height(h);
            if (main) {
                wuxc::Border circle;
                circle.Width(w);
                circle.Height(w);
                circle.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(w / 2));
                circle.Background(retro::Brush(c[7]));
                ui->paint.push_back({circle.Background().as<wuxm::SolidColorBrush>(), 7});
                wuxc::Canvas::SetTop(circle, (h - w) / 2);
                holder.Children().Append(circle);
            }
            for (int kind : {i, 3}) {
                if (kind == 3 && !main) continue;
                wuxc::Canvas shape;
                for (const auto& points : ControlIcon(kind)) {
                    wuxs::Polygon polygon;
                    for (const auto& pt : points) {
                        polygon.Points().Append({(float)(w / 2 + pt.first * b), (float)(h / 2 + pt.second * b)});
                    }
                    const uint32_t ink = !main ? c[7] : c[8] != kNone ? c[8] : 0x111111;
                    polygon.Fill(retro::Brush(ink));
                    if (!main || c[8] != kNone) {
                        ui->paint.push_back({polygon.Fill().as<wuxm::SolidColorBrush>(), main ? 8 : 7});
                    }
                    shape.Children().Append(polygon);
                }
                holder.Children().Append(shape);
                if (main && kind == 1) ui->playIcon = shape;
                if (kind == 3) {
                    ui->pauseIcon = shape;
                    shape.Visibility(wux::Visibility::Collapsed);
                }
            }
            button.Child(holder);
        }
        auto session = ui->session;
        button.Width(at.btnW);
        button.Height(at.btnH);
        retro::Feedback(button);
        button.PointerPressed([session, i](auto&&, auto&& e) {
            e.Handled(true);
            try {
                auto s = *session;
                DiagLog(L"Lyrics widget: button %d pressed, media session %s", i, s ? L"found" : L"missing");
                if (!s) return;
                if (i == 0) s.TrySkipPreviousAsync();
                else if (i == 1) s.TryTogglePlayPauseAsync();
                else s.TrySkipNextAsync();
            } catch (...) {
            }
        });
        button.Tapped([](auto&&, auto&& e) { e.Handled(true); });
        retro::Place(canvas, button, 300 - at.btnW / 2 + (i - 1) * at.pitch, at.btnY, at.btnW, at.btnH);
        if (hidden & (1 << 7)) button.Visibility(wux::Visibility::Collapsed);
    }
    if (!(hidden & ((1 << 5) | (1 << 6)))) {
        wuxc::Border grab;
        grab.Background(retro::Brush(0));
        grab.Background().Opacity(0.01);
        std::weak_ptr<Ui> target = ui;
        retro::DragLine(grab, at.barW, [target](double to, int phase) {
            auto self = target.lock();
            if (!self || self->songLength <= 0) return;
            const auto now = std::chrono::steady_clock::now();
            if (phase < 0) {
                self->holdUntil = {};
                return;
            }
            self->position = to * self->songLength;
            self->stamp = now;
            self->holdUntil = now + std::chrono::milliseconds(phase ? 1500 : 60000);
            self->at.Text(Time(self->position));
            if (phase) retro::Seek(*self->session, to);
        });
        retro::Place(canvas, grab, at.barX, at.barY - 10, at.barW, at.barH + 20);
    }
    const std::pair<wuxc::TextBlock, int> texts[] = {{ui->current, 0}, {ui->artist, 2}, {ui->title, 3},
                                                    {ui->at, 4}, {ui->length, 4}};
    for (auto& [text, part] : texts) ui->paint.push_back({text.Foreground().as<wuxm::SolidColorBrush>(), part});
    ui->paint.push_back({track.Fill().as<wuxm::SolidColorBrush>(), 6});
    ui->paint.push_back({ui->progress.Fill().as<wuxm::SolidColorBrush>(), 5});
    ui->colors = c;
    ui->foundAt = std::chrono::steady_clock::now();
    for (const wux::UIElement element : {wux::UIElement(ui->stage), wux::UIElement(ui->current)}) {
        wuxh::ElementCompositionPreview::SetIsTranslationEnabled(element, true);
        wuxh::ElementCompositionPreview::GetElementVisual(element).Properties().InsertVector3(L"Translation", {0.0f, 0.0f, 0.0f});
    }
    const std::pair<wux::UIElement, int> parts[] = {{ui->stage, 0}, {ui->current, 0}, {ui->artist, 2},
        {ui->title, 3}, {ui->at, 4}, {ui->length, 4}, {ui->progress, 5}, {track, 6}};
    for (auto& [element, part] : parts) {
        if (hidden & (1 << part)) element.Visibility(wux::Visibility::Collapsed);
    }
    wuxc::Viewbox view;
    view.Width(px * 16);
    view.Child(canvas);
    panel.Children().Clear();
    panel.Children().Append(view);

    ui->host = panel;
    std::weak_ptr<Ui> weak = ui;
    ui->timer.Interval(std::chrono::milliseconds(16));
    ui->tick = ui->timer.Tick([weak](auto&&, auto&&) {
        if (auto self = weak.lock()) {
            if (++self->frame % 6 == 0) {
                Update(*self);
                self->reveal.Set(self->host, self->playing);
            }
            try {
                Animate(*self);
            } catch (winrt::hresult_error const& e) {
                DiagLog(L"Lyrics animation failed (0x%08X)", (uint32_t)e.code());
            }
        }
    });
    ui->timer.Start();
    Update(*ui);
    ui->reveal.Set(panel, ui->playing);
    return ui;
}
}

namespace spot {
namespace wgi = winrt::Windows::Graphics::Imaging;
namespace wmctl = winrt::Windows::Media::Control;
namespace wfc = winrt::Windows::Foundation::Collections;

std::wstring AlbumColors(uint32_t base) {
    constexpr double kMix[kSpotParts] = {-0.65, 0.8, 0.6, 0.6, 0.7, 0.85, -0.65, 0.35, 0.25, -0.35, 0.6};
    std::wstring out;
    for (double m : kMix) {
        WCHAR hex[8];
        swprintf_s(hex, L"%06X", lyricsw::Mix(base, m > 0 ? 0xFFFFFF : 0x000000, std::abs(m)));
        if (!out.empty()) out += L',';
        out += hex;
    }
    return out;
}

struct Ui {
    wuxc::StackPanel host{nullptr};
    PlayerReveal reveal;
    std::wstring note;
    std::wstring albumColors;
    int recheck = 0;
    wux::DispatcherTimer timer;
    winrt::event_token tick{};
    PlayerTune tune;
    std::wstring colors, mode;
    wuxc::Grid back{nullptr};
    std::wstring backKey;
    ~Ui() {
        if (tick) {
            timer.Stop();
            timer.Tick(tick);
        }
    }
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> colorStream{nullptr};
    wf::IAsyncOperation<wgi::BitmapDecoder> decoder{nullptr};
    wf::IAsyncOperation<wgi::PixelDataProvider> pixels{nullptr};
    std::chrono::steady_clock::time_point noteUntil{}, holdUntil{};
    double drag = -1, length = 0;
    wf::IAsyncOperation<bool> command{nullptr};
    wf::IAsyncOperation<retro::Manager> request{nullptr};
    retro::Manager manager{nullptr};
    wf::IAsyncOperation<wmctl::GlobalSystemMediaTransportControlsSessionMediaProperties> props{nullptr};
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> thumb{nullptr};
    std::shared_ptr<retro::Session> session = std::make_shared<retro::Session>(nullptr);
    wuxc::Canvas picture{nullptr};
    wuxm::ImageBrush art;
    SpotState state;
    std::wstring key, drawn;
    wuxc::Viewbox view{nullptr};
    wuxc::StackPanel home{nullptr};
    winrt::com_ptr<IAudioEndpointVolume> volume;
    bool big = false, volumeLogged = false, dragging = false;
};

IAudioEndpointVolume* Volume(Ui& ui) {
    if (ui.volume) return ui.volume.get();
    winrt::com_ptr<IMMDeviceEnumerator> devices;
    winrt::com_ptr<IMMDevice> speaker;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  devices.put_void());
    if (SUCCEEDED(hr)) hr = devices->GetDefaultAudioEndpoint(eRender, eMultimedia, speaker.put());
    if (SUCCEEDED(hr)) {
        hr = speaker->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, ui.volume.put_void());
    }
    if (FAILED(hr) && !ui.volumeLogged) {
        ui.volumeLogged = true;
        DiagLog(L"Spotify widget: volume is not available (0x%08X)", (uint32_t)hr);
    }
    return ui.volume.get();
}

void ReadVolume(Ui& ui) {
    IAudioEndpointVolume* volume = Volume(ui);
    if (!volume) return;
    float level = 0;
    BOOL muted = FALSE;
    if (FAILED(volume->GetMasterVolumeLevelScalar(&level)) || FAILED(volume->GetMute(&muted))) {
        ui.volume = nullptr;
        return;
    }
    ui.state.volume = level;
    ui.state.muted = muted != FALSE;
}

wuxm::Brush Paint(const SpotShape& s) {
    auto argb = [](uint32_t rgb) {
        return wu::ColorHelper::FromArgb(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
    };
    if (!s.color2) return wuxm::SolidColorBrush(argb(s.color));
    wuxm::LinearGradientBrush brush;
    brush.StartPoint({0.0f, 0.5f});
    brush.EndPoint({1.0f, 0.5f});
    for (int i = 0; i < 2; i++) {
        wuxm::GradientStop stop;
        stop.Color(argb(i ? s.color2 : s.color));
        stop.Offset(i);
        brush.GradientStops().Append(stop);
    }
    return brush;
}

void Draw(Ui& ui, const SpotScene& scene) {
    auto children = ui.picture.Children();
    children.Clear();
    for (const auto& s : scene.shapes) {
        if (s.kind == SpotShape::Box || s.kind == SpotShape::Art) {
            wuxc::Border box;
            box.Width(s.w);
            box.Height(s.h);
            box.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(s.r));
            if (s.kind == SpotShape::Art) box.Background(ui.art);
            else box.Background(Paint(s));
            retro::Place(ui.picture, box, s.x, s.y, s.w, s.h);
        } else if (s.kind == SpotShape::Text) {
            wuxc::TextBlock text;
            text.Text(s.text);
            text.FontFamily(wuxm::FontFamily(L"Segoe UI"));
            text.FontSize(s.r);
            if (s.bold) text.FontWeight(winrt::Windows::UI::Text::FontWeight{700});
            text.Foreground(Paint(s));
            text.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            retro::Place(ui.picture, text, s.x, s.y, s.w, s.h);
        } else if (s.kind == SpotShape::Fill) {
            wuxs::Polygon polygon;
            for (const auto& pt : s.points) polygon.Points().Append({(float)pt.first, (float)pt.second});
            polygon.Fill(Paint(s));
            children.Append(polygon);
        } else {
            wuxs::Polyline path;
            for (const auto& pt : s.points) path.Points().Append({(float)pt.first, (float)pt.second});
            path.Stroke(Paint(s));
            path.StrokeThickness(s.r);
            children.Append(path);
        }
    }
}

void Resize(Ui& ui, double px) {
    ui.view.RenderTransform(nullptr);
    ui.view.Width(px * (ui.big ? 17 : 11));
    if (auto box = ui.home.Parent().try_as<wux::FrameworkElement>()) {
        wuxc::Canvas::SetZIndex(box, ui.big ? 1 : 0);
    }
    if (!ui.big) return;
    constexpr double kGap = 8;
    const auto screen = wux::Window::Current().Bounds();
    auto bounds = [&]() {
        ui.view.UpdateLayout();
        return ui.view.TransformToVisual(nullptr).TransformBounds(
            {0, 0, (float)ui.view.ActualWidth(), (float)ui.view.ActualHeight()});
    };
    wf::Rect r = bounds();
    if (r.Width <= 0 || r.Height <= 0) return;
    const double fit = std::min((screen.Width - 2 * kGap) / r.Width, (screen.Height - 2 * kGap) / r.Height);
    if (fit < 1) {
        ui.view.Width(ui.view.Width() * fit);
        r = bounds();
    }
    auto push = [&](double from, double size, double room) {
        return std::max(kGap, std::min(from, room - kGap - size)) - from;
    };
    const float dx = (float)push(r.X, r.Width, screen.Width), dy = (float)push(r.Y, r.Height, screen.Height);
    if (dx == 0 && dy == 0) return;
    const auto back = ui.home.TransformToVisual(nullptr).Inverse();
    const auto from = back.TransformPoint({0, 0}), to = back.TransformPoint({dx, dy});
    wuxm::TranslateTransform shift;
    shift.X(to.X - from.X);
    shift.Y(to.Y - from.Y);
    ui.view.RenderTransform(shift);
}

void Note(Ui& ui, PCWSTR text) {
    ui.note = text;
    ui.noteUntil = std::chrono::steady_clock::now() + std::chrono::seconds(4);
}

void Backdrop(Ui& ui, const SpotState& state, double height) {
    const uint32_t rgb = SpotColor(state.colors, 0, 0x1F1F1F);
    const std::wstring key = state.bg + L'|' + std::to_wstring(rgb) + L'|' + std::to_wstring(state.sharp) + L'|' +
                             std::to_wstring(height);
    if (!ui.back || key == ui.backKey) return;
    ui.backKey = key;
    auto children = ui.back.Children();
    children.Clear();
    ui.back.Width(320);
    ui.back.Height(height);
    if (!SpotLayered(state.bg) || state.bg == L"clear") return;

    const double radius = state.sharp ? 0 : 12;
    auto rect = [&](const wuxm::Brush& fill) {
        wuxs::Rectangle r;
        r.Width(320);
        r.Height(height);
        r.RadiusX(radius);
        r.RadiusY(radius);
        r.Fill(fill);
        return r;
    };
    auto argb = [](uint8_t a, uint32_t c) {
        return wu::ColorHelper::FromArgb(a, (c >> 16) & 255, (c >> 8) & 255, c & 255);
    };
    const bool blur = state.bg.rfind(L"blur", 0) == 0, liquid = state.bg == L"liquid";
    if (blur) children.Append(rect(ui.art));

    wuxs::Rectangle mask = rect(wuxm::SolidColorBrush(wu::Colors::White()));
    wuxc::Grid holder, host;
    holder.Opacity(0.004);
    holder.Children().Append(mask);
    children.Append(holder);
    host.Width(320);
    host.Height(height);
    children.Append(host);
    constexpr int kBlur[] = {30, 70, 120, 200};
    const int step = blur && state.bg.size() == 5 ? std::clamp(state.bg[4] - L'1', 0, 3) : 1;
    const int level = blur ? kBlur[step] : liquid ? 140 : 80;
    Look look;
    if (!liquid) look.v[kEdge] = 0;
    clockkit::AttachLiquidGlassBackdrop(host, mask.GetAlphaMask(), level, look, false, 0, 0, false);

    if (blur) {
        children.Append(rect(wuxm::SolidColorBrush(argb(110, 0))));
        return;
    }
    wuxs::Rectangle face = rect(liquid ? clockkit::CreateLiquidGlassFillBrush(argb(255, rgb), level)
                                       : wuxm::Brush(wuxm::SolidColorBrush(argb(95, rgb))));
    face.Stroke(liquid ? clockkit::CreateLiquidGlassRimBrush(argb(255, rgb), level)
                       : wuxm::Brush(wuxm::SolidColorBrush(argb(60, 0xFFFFFF))));
    face.StrokeThickness(1);
    children.Append(face);
}

void Redraw(Ui& ui, const PlayerTune& tune) {
    SpotState shown = ui.state;
    if (std::chrono::steady_clock::now() < ui.noteUntil) shown.artist = ui.note;
    const SpotScene scene = MakeSpotify(shown, tune);
    Backdrop(ui, shown, scene.height);
    Draw(ui, scene);
}

void SetVolume(Ui& ui, double to, const PlayerTune& tune) {
    IAudioEndpointVolume* volume = Volume(ui);
    if (!volume) return;
    volume->SetMasterVolumeLevelScalar((float)Clamp01(to), nullptr);
    volume->SetMute(FALSE, nullptr);
    ReadVolume(ui);
    Redraw(ui, tune);
}

void Build(const wuxc::StackPanel& panel, const std::shared_ptr<Ui>& ui, double px, const PlayerTune& tune) {
    const SpotScene scene = MakeSpotify(ui->state, tune);
    wuxc::Canvas canvas, picture;
    canvas.Width(320);
    canvas.Height(scene.height);
    ui->picture = picture;
    wuxc::Viewbox view;
    ui->view = view;
    ui->home = panel;
    ui->art.Stretch(wuxm::Stretch::UniformToFill);
    ui->back = wuxc::Grid();
    canvas.Children().Append(ui->back);
    canvas.Children().Append(picture);
    std::weak_ptr<Ui> weak = ui;
    for (const auto& hit : scene.hits) {
        wuxc::Border area;
        area.Background(retro::Brush(0));
        area.Background().Opacity(0.01);
        const SpotAction action = hit.action;
        const double width = hit.w;
        if (action == kSpotSeek) {
            retro::DragLine(area, width, [weak, tune](double to, int phase) {
                auto self = weak.lock();
                if (!self || self->length <= 0) return;
                const auto now = std::chrono::steady_clock::now();
                if (phase < 0) {
                    self->drag = -1;
                    return;
                }
                self->drag = self->state.done = to;
                self->state.at = lyricsw::Time(to * self->length);
                self->holdUntil = now + std::chrono::milliseconds(phase ? 1500 : 60000);
                if (phase) retro::Seek(*self->session, to);
                Redraw(*self, tune);
            });
            retro::Place(canvas, area, hit.x, hit.y, hit.w, hit.h);
            continue;
        }
        if (action != kSpotVolume) {
            area.Width(hit.w);
            area.Height(hit.h);
            retro::Feedback(area);
        }
        area.PointerPressed([weak, action, width, px, tune](auto&& sender, auto&& e) {
            e.Handled(true);
            auto self = weak.lock();
            if (!self) return;
            DiagLog(L"Spotify widget: action %d pressed, media session %s", (int)action,
                    *self->session ? L"found" : L"missing");
            try {
                if (action == kSpotExpand) {
                    self->big = !self->big;
                    Resize(*self, px);
                    return;
                }
                if (action == kSpotVolume) {
                    auto element = sender.template as<wux::UIElement>();
                    self->dragging = element.CapturePointer(e.Pointer());
                    SetVolume(*self, e.GetCurrentPoint(element).Position().X / width, tune);
                    return;
                }
                if (action == kSpotMute) {
                    IAudioEndpointVolume* volume = Volume(*self);
                    if (!volume) return;
                    volume->SetMute(!self->state.muted, nullptr);
                    ReadVolume(*self);
                    Redraw(*self, tune);
                    return;
                }
                auto s = *self->session;
                if (!s) {
                    Note(*self, L"No media player found");
                    Redraw(*self, tune);
                    return;
                }
                if (action == kSpotPrev) self->command = s.TrySkipPreviousAsync();
                else if (action == kSpotNext) self->command = s.TrySkipNextAsync();
                else if (action == kSpotPlay) self->command = s.TryTogglePlayPauseAsync();
                else if (action == kSpotShuffle) self->command = s.TryChangeShuffleActiveAsync(!self->state.shuffle);
                else if (action == kSpotRepeat) {
                    using Mode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
                    self->command = s.TryChangeAutoRepeatModeAsync(self->state.repeat == 0   ? Mode::List
                                                   : self->state.repeat == 2 ? Mode::Track
                                                                             : Mode::None);
                }
            } catch (winrt::hresult_error const& failure) {
                DiagLog(L"Spotify widget: action %d failed (0x%08X)", (int)action, (uint32_t)failure.code());
                WCHAR text[64];
                wsprintfW(text, L"Button failed: 0x%08X", (uint32_t)failure.code());
                Note(*self, text);
                Redraw(*self, tune);
            }
        });
        if (action == kSpotVolume) {
            area.ManipulationMode(wux::Input::ManipulationModes::None);
            area.PointerMoved([weak, width, tune](auto&& sender, auto&& e) {
                auto self = weak.lock();
                if (!self || !self->dragging) return;
                e.Handled(true);
                try {
                    const auto point = e.GetCurrentPoint(sender.template as<wux::UIElement>()).Position();
                    SetVolume(*self, point.X / width, tune);
                } catch (...) {
                }
            });
            auto stop = [weak](auto&&, auto&& e) {
                e.Handled(true);
                if (auto self = weak.lock()) self->dragging = false;
            };
            area.PointerReleased(stop);
            area.PointerCanceled(stop);
            area.PointerCaptureLost(stop);
        }
        area.Tapped([](auto&&, auto&& e) { e.Handled(true); });
        retro::Place(canvas, area, hit.x, hit.y, hit.w, hit.h);
    }
    view.Width(px * 11);
    view.Child(canvas);
    panel.Children().Clear();
    panel.Children().Append(view);
}

void StepAlbum(Ui& ui) {
    if (ui.colorStream && ui.colorStream.Status() != wf::AsyncStatus::Started) {
        if (ui.colorStream.Status() == wf::AsyncStatus::Completed)
            ui.decoder = wgi::BitmapDecoder::CreateAsync(ui.colorStream.GetResults());
        ui.colorStream = nullptr;
    }
    if (ui.decoder && ui.decoder.Status() != wf::AsyncStatus::Started) {
        if (ui.decoder.Status() == wf::AsyncStatus::Completed) {
            wgi::BitmapTransform small;
            small.ScaledWidth(16);
            small.ScaledHeight(16);
            ui.pixels = ui.decoder.GetResults().GetPixelDataAsync(
                wgi::BitmapPixelFormat::Bgra8, wgi::BitmapAlphaMode::Ignore, small,
                wgi::ExifOrientationMode::IgnoreExifOrientation, wgi::ColorManagementMode::DoNotColorManage);
        }
        ui.decoder = nullptr;
    }
    if (ui.pixels && ui.pixels.Status() != wf::AsyncStatus::Started) {
        if (ui.pixels.Status() == wf::AsyncStatus::Completed) {
            auto data = ui.pixels.GetResults().DetachPixelData();
            ui.albumColors = AlbumColors(lyricsw::Dominant(data.data(), data.size() / 4));
        }
        ui.pixels = nullptr;
    }
}

void Tick(Ui& ui) {
    const PlayerTune& tune = ui.tune;
    const bool fromAlbum = ui.mode.rfind(L"album", 0) == 0;
    const bool needsCover = fromAlbum || SpotBackground(ui.mode) == L"cover";
    SpotState& now = ui.state;
    try {
        if (!ui.manager) {
            if (!ui.request) ui.request = retro::Manager::RequestAsync();
            if (ui.request.Status() == wf::AsyncStatus::Completed) ui.manager = ui.request.GetResults();
        }
        retro::Session s{nullptr};
        if (ui.manager) s = ui.manager.GetCurrentSession();
        *ui.session = s;
        if (!s) {
            const double volume = now.volume;
            const bool muted = now.muted;
            const bool sharp = now.sharp;
            const std::wstring bg = now.bg;
            now = SpotState();
            now.bg = bg;
            now.sharp = sharp;
            ui.albumColors.clear();
            ui.colorStream = nullptr;
            ui.decoder = nullptr;
            ui.pixels = nullptr;
            now.volume = volume;
            now.muted = muted;
            now.title = L"No music";
            ui.key.clear();
            ui.art.ImageSource(nullptr);
        } else {
            const auto info = s.GetPlaybackInfo();
            now.playing = info.PlaybackStatus() ==
                          wmctl::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            const auto shuffle = info.IsShuffleActive();
            now.shuffle = shuffle && shuffle.Value();
            using Mode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
            const auto mode = info.AutoRepeatMode();
            now.repeat = !mode || mode.Value() == Mode::None ? 0 : mode.Value() == Mode::Track ? 1 : 2;
            const auto t = s.GetTimelineProperties();
            auto seconds = [](wf::TimeSpan span) { return std::chrono::duration<double>(span).count(); };
            const double length = seconds(t.EndTime() - t.StartTime());
            double at = seconds(t.Position() - t.StartTime());
            if (now.playing) {
                at += seconds(std::chrono::duration_cast<wf::TimeSpan>(winrt::clock::now() - t.LastUpdatedTime()));
            }
            if (length > 0) at = std::fmin(at, length);
            ui.length = length;
            if (ui.drag >= 0 && std::chrono::steady_clock::now() < ui.holdUntil) at = ui.drag * length;
            else ui.drag = -1;
            now.done = length > 0 ? Clamp01(at / length) : 0;
            now.at = lyricsw::Time(at);
            now.end = lyricsw::Time(length);

            if (!ui.props) ui.props = s.TryGetMediaPropertiesAsync();
            if (ui.props.Status() != wf::AsyncStatus::Started) {
                if (ui.props.Status() == wf::AsyncStatus::Completed) {
                    if (auto p = ui.props.GetResults()) {
                        now.title = p.Title().c_str();
                        now.artist = p.Artist().c_str();
                        const bool changed = now.artist + L'\x1f' + now.title != ui.key;
                        if (changed) {
                            ui.key = now.artist + L'\x1f' + now.title;
                            ui.art.ImageSource(nullptr);
                            ui.recheck = 30;
                        }
                        if (changed || (ui.recheck > 0 && (--ui.recheck == 20 || ui.recheck == 0))) {
                            ui.thumb = nullptr;
                            ui.colorStream = nullptr;
                            ui.decoder = nullptr;
                            ui.pixels = nullptr;
                            if (auto reference = p.Thumbnail()) {
                                ui.thumb = reference.OpenReadAsync();
                                if (needsCover) ui.colorStream = reference.OpenReadAsync();
                            } else {
                                ui.albumColors.clear();
                            }
                        }
                    }
                }
                ui.props = nullptr;
            }
        }
        if (ui.thumb && ui.thumb.Status() != wf::AsyncStatus::Started) {
            if (ui.thumb.Status() == wf::AsyncStatus::Completed) {
                wuxm::Imaging::BitmapImage image;
                image.SetSourceAsync(ui.thumb.GetResults());
                ui.art.ImageSource(image);
            }
            ui.thumb = nullptr;
        }
        if (ui.command && ui.command.Status() != wf::AsyncStatus::Started) {
            const bool accepted = ui.command.Status() == wf::AsyncStatus::Completed && ui.command.GetResults();
            ui.command = nullptr;
            DiagLog(L"Spotify widget: Windows %s the command", accepted ? L"accepted" : L"refused");
            if (!accepted) {
                Note(ui, L"Windows refused that button");
                ui.drawn.clear();
            }
        }
        ReadVolume(ui);
        StepAlbum(ui);
        now.colors = fromAlbum && !ui.albumColors.empty() ? ui.albumColors : ui.colors;
        now.bg = SpotBackground(ui.mode);
        if (now.bg == L"black") {
            now.colors = retro::SetColor(now.colors, 0, L"000000", kSpotParts);
        } else if (now.bg == L"cover" && !ui.albumColors.empty()) {
            now.colors = retro::SetColor(now.colors, 0, ui.albumColors.substr(0, 6), kSpotParts);
        }
        const std::wstring look = now.colors + L'|' + now.bg + L'|' + std::to_wstring((int)(now.volume * 100) * 2 + now.muted) + L'|' + now.title + L'|' + now.artist + L'|' + now.at + L'|' + now.end + L'|' +
                                  std::to_wstring(now.playing * 8 + now.shuffle * 4 + now.repeat) + L'|' +
                                  std::to_wstring(std::chrono::steady_clock::now() < ui.noteUntil);
        if (look != ui.drawn) {
            ui.drawn = look;
            Redraw(ui, tune);
        }
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Spotify widget: %s (0x%08X)", e.message().c_str(), (uint32_t)e.code());
        ui.props = nullptr;
        ui.thumb = nullptr;
    }
    ui.reveal.Set(ui.host, ui.state.playing);
}
void Show(const wuxc::StackPanel& panel, std::shared_ptr<clockkit::ArtState>& state, double px,
          const PlayerTune& tune, const std::wstring& colors, const std::wstring& mode, bool sharp) {
    if (!state) state = std::make_shared<clockkit::ArtState>();
    if (!state->retro) {
        auto made = std::make_shared<Ui>();
        Build(panel, made, px, tune);
        made->host = panel;
        std::weak_ptr<Ui> weak = made;
        made->timer.Interval(std::chrono::milliseconds(100));
        made->tick = made->timer.Tick([weak](auto&&, auto&&) {
            if (auto self = weak.lock()) Tick(*self);
        });
        made->timer.Start();
        state->retro = made;
    }
    Ui& ui = *static_cast<Ui*>(state->retro.get());
    ui.tune = tune;
    ui.colors = colors;
    ui.mode = mode;
    ui.state.sharp = sharp;
    Tick(ui);
}
}


namespace viz {
constexpr int kStyles = 5;
const PCWSTR kStyleNames[kStyles] = {L"Bars", L"Mirrored bars", L"LED blocks", L"Dot wave", L"Circle"};
constexpr int kBars = 48;
constexpr int kBlocks = 12;
constexpr double kW = 600, kH = 200;

enum { kGradient, kRainbow, kMovingRainbow, kAlbum };
struct Look { int style = 0; uint32_t a = 0xC23BC8, b = 0xC23BC8; int mode = kGradient, length = 100, tall = 100; };

Look Parse(const std::wstring& text) {
    std::wstring f[6];
    size_t start = 0;
    for (int i = 0; i < 6 && start <= text.size(); i++) {
        const size_t end = std::min(text.find(L',', start), text.size());
        f[i] = text.substr(start, end - start);
        start = end + 1;
    }
    Look out;
    out.style = std::clamp(_wtoi(f[0].c_str()), 0, kStyles - 1);
    if (f[1].size() == 6) out.a = wcstoul(f[1].c_str(), nullptr, 16);
    out.b = f[2].size() == 6 ? wcstoul(f[2].c_str(), nullptr, 16) : out.a;
    out.mode = std::clamp(_wtoi(f[3].c_str()), 0, (int)kAlbum);
    if (!f[4].empty()) out.length = std::clamp(_wtoi(f[4].c_str()), 25, 400);
    if (!f[5].empty()) out.tall = std::clamp(_wtoi(f[5].c_str()), 25, 300);
    return out;
}

std::wstring Pack(const Look& look) {
    WCHAR out[48];
    swprintf_s(out, L"%d,%06X,%06X,%d,%d,%d", look.style, look.a, look.b, look.mode, look.length, look.tall);
    return out;
}

uint32_t Shade(const Look& look, int i, int n, double phase) {
    uint32_t out = 0;
    if (look.mode == kRainbow || look.mode == kMovingRainbow) {
        const double hue = (double)i / n + (look.mode == kMovingRainbow ? phase : 0);
        for (int c = 0; c < 3; c++) {
            const double k = fmod(hue * 6 + 1 + 2 * c, 6.0);
            const double v = 1 - std::clamp(std::min(k, 4 - k), 0.0, 1.0);
            out |= (uint32_t)(v * 255 + 0.5) << (c * 8);
        }
        return out;
    }
    const double t = i / (n - 1.0);
    for (int shift = 0; shift < 24; shift += 8) {
        const double x = (look.a >> shift) & 255, y = (look.b >> shift) & 255;
        out |= (uint32_t)(x + (y - x) * t + 0.5) << shift;
    }
    return out;
}

int Length(const Look& look) {
    return look.style == 4 ? 100 : look.length;
}

double Height(const Look& look) {
    return look.style == 4 ? kH : kH * look.tall / 100;
}

std::vector<double> Stretch(const double (&band)[kBars], int length) {
    std::vector<double> out(kBars * length / 100);
    for (size_t i = 0; i < out.size(); i++) {
        const double at = i * (kBars - 1.0) / (out.size() - 1);
        const int k = std::min((int)at, kBars - 2);
        out[i] = band[k] + (band[k + 1] - band[k]) * (at - k);
    }
    return out;
}

double Level(int i, double s, double loud) {
    return sound::Level(i, kBars, s, loud);
}

template <class Rect>
void Layout(int style, const std::vector<double>& level, double high, Rect rect) {
    const double pitch = kW / kBars, w = pitch * 0.72;
    for (int i = 0; i < (int)level.size(); i++) {
        const double x = i * pitch + (pitch - w) / 2, v = level[i];
        if (style == 0) {
            rect(i, x, high - v * high, w, v * high, false);
        } else if (style == 1) {
            rect(i, x, (high - v * high) / 2, w, v * high, true);
        } else if (style == 2) {
            const int lit = std::max(1, (int)std::lround(v * kBlocks));
            const double step = high / kBlocks;
            for (int k = 0; k < lit; k++) rect(i, x, high - (k + 1) * step, w, step * 0.7, false);
        } else if (style == 3) {
            rect(i, x, (high - w) * (1 - v), w, w, true);
        }
    }
}

struct Point2 { double x, y; };
std::pair<Point2, Point2> Spoke(int i, double v) {
    const double a = i * 2 * 3.14159265358979 / kBars - 3.14159265358979 / 2;
    const double r0 = 52, r1 = r0 + 4 + v * 44;
    return {{kW / 2 + cos(a) * r0, kH / 2 + sin(a) * r0}, {kW / 2 + cos(a) * r1, kH / 2 + sin(a) * r1}};
}

struct Ui {
    Look look;
    wux::DispatcherTimer timer;
    winrt::event_token tick{};
    wuxc::Canvas canvas{nullptr};
    std::vector<wuxs::Rectangle> boxes;
    std::vector<wuxs::Line> lines;
    sound::Source audio;
    double level[kBars] = {};
    spot::Ui cover;
    int wait = 0;
    ~Ui() {
        if (tick) {
            timer.Stop();
            timer.Tick(tick);
        }
    }
};

void Cover(Ui& ui) {
    spot::Ui& c = ui.cover;
    try {
        if (!c.manager) {
            if (!c.request) c.request = retro::Manager::RequestAsync();
            if (c.request.Status() == wf::AsyncStatus::Completed) c.manager = c.request.GetResults();
            return;
        }
        if (!c.props && !c.colorStream && !c.decoder && !c.pixels && ui.wait-- <= 0) {
            ui.wait = 60;
            if (auto s = c.manager.GetCurrentSession()) c.props = s.TryGetMediaPropertiesAsync();
            else c.albumColors.clear();
        }
        if (c.props && c.props.Status() != wf::AsyncStatus::Started) {
            if (c.props.Status() == wf::AsyncStatus::Completed) {
                auto p = c.props.GetResults();
                if (p && p.Thumbnail()) c.colorStream = p.Thumbnail().OpenReadAsync();
                else c.albumColors.clear();
            }
            c.props = nullptr;
        }
        spot::StepAlbum(c);
    } catch (winrt::hresult_error const&) {
        c.props = nullptr;
        c.colorStream = nullptr;
        c.decoder = nullptr;
        c.pixels = nullptr;
    }
}

wu::Color Rgb(uint32_t rgb) {
    return wu::ColorHelper::FromArgb(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

void Frame(Ui& ui) {
    double now[kBars], level[kBars];
    ui.audio.Bands(now, kBars);
    ui.canvas.Opacity(ui.audio.audible && GetTickCount64() - ui.audio.audible < 2000 ? 1.0 : 0.0);
    for (int i = 0; i < kBars; i++) {
        ui.level[i] += (now[i] - ui.level[i]) * (now[i] > ui.level[i] ? 0.8 : 0.3);
        level[i] = std::max(0.03, ui.level[i]);
    }

    Look look = ui.look;
    if (look.mode == kAlbum) {
        Cover(ui);
        if (!ui.cover.albumColors.empty()) {
            const auto album = retro::Colors(ui.cover.albumColors);
            look.a = album[7];
            look.b = album[4];
        }
    }
    const double phase = fmod(ui.audio.seconds * 0.1, 1.0);

    if (look.style == 4) {
        for (int i = 0; i < kBars; i++) {
            const auto ends = Spoke(i, level[i]);
            ui.lines[i].X2(ends.second.x);
            ui.lines[i].Y2(ends.second.y);
            const auto color = Rgb(Shade(look, i, kBars, phase));
            auto brush = ui.lines[i].Stroke().try_as<wuxm::SolidColorBrush>();
            if (brush && brush.Color() != color) brush.Color(color);
        }
        return;
    }
    const std::vector<double> bars = Stretch(level, Length(look));
    size_t used = 0;
    Layout(look.style, bars, Height(look), [&](int i, double x, double y, double w, double h, bool round) {
        if (used == ui.boxes.size()) {
            wuxs::Rectangle r;
            ui.canvas.Children().Append(r);
            ui.boxes.push_back(r);
        }
        auto& r = ui.boxes[used++];
        auto brush = r.Fill().try_as<wuxm::SolidColorBrush>();
        const auto color = Rgb(Shade(look, i, (int)bars.size(), phase));
        if (!brush) r.Fill(wuxm::SolidColorBrush(color));
        else if (brush.Color() != color) brush.Color(color);
        r.RadiusX(round ? w / 2 : 0);
        r.RadiusY(round ? w / 2 : 0);
        r.Width(w);
        r.Height(h);
        wuxc::Canvas::SetLeft(r, x);
        wuxc::Canvas::SetTop(r, y);
        r.Visibility(wux::Visibility::Visible);
    });
    for (; used < ui.boxes.size(); used++) ui.boxes[used].Visibility(wux::Visibility::Collapsed);
}

void Show(const wuxc::StackPanel& panel, std::shared_ptr<clockkit::ArtState>& state, double px,
          const std::wstring& text) {
    if (!state) state = std::make_shared<clockkit::ArtState>();
    if (state->retro) return;
    auto ui = std::make_shared<Ui>();
    ui->look = Parse(text);
    ui->canvas = wuxc::Canvas();
    ui->canvas.Width(kW * Length(ui->look) / 100);
    ui->canvas.Height(Height(ui->look));
    if (ui->look.style == 4) {
        for (int i = 0; i < kBars; i++) {
            wuxs::Line line;
            line.Stroke(wuxm::SolidColorBrush(Rgb(Shade(ui->look, i, kBars, 0))));
            line.StrokeThickness(5);
            const auto ends = Spoke(i, 0);
            line.X1(ends.first.x);
            line.Y1(ends.first.y);
            ui->canvas.Children().Append(line);
            ui->lines.push_back(line);
        }
    }
    wuxc::Viewbox view;
    view.Width(px * 14 * Length(ui->look) / 100);
    view.Child(ui->canvas);
    panel.Children().Clear();
    panel.Children().Append(view);

    std::weak_ptr<Ui> weak = ui;
    ui->timer.Interval(std::chrono::milliseconds(33));
    ui->tick = ui->timer.Tick([weak](auto&&, auto&&) {
        if (auto self = weak.lock()) {
            try {
                Frame(*self);
            } catch (winrt::hresult_error const& e) {
                DiagLog(L"Visualizer failed (0x%08X)", (uint32_t)e.code());
                self->timer.Stop();
            }
        }
    });
    state->retro = ui;
    Frame(*ui);
    ui->timer.Start();
}
}

namespace builtin {
namespace wmctl = winrt::Windows::Media::Control;
using Clock = std::chrono::steady_clock;

struct Song {
    wf::IAsyncOperation<retro::Manager> request{nullptr};
    retro::Manager manager{nullptr};
    wf::IAsyncOperation<wmctl::GlobalSystemMediaTransportControlsSessionMediaProperties> props{nullptr};
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> thumb{nullptr};
    wuxm::Imaging::BitmapImage art{nullptr};
    std::wstring title, artist, album;
    double position = 0, length = 0;
    bool loaded = false, playing = false;
    lyricsw::SongData words;
    std::wstring wordsFor;
    int artVersion = 0;
    Clock::time_point polled{}, artRetry{};
};
std::unique_ptr<Song> g_song;
std::map<std::wstring, std::pair<FILETIME, wuxm::Imaging::BitmapImage>> g_images;

void Reset() {
    g_song.reset();
    g_images.clear();
}

Song& PollSong() {
    if (!g_song) g_song = std::make_unique<Song>();
    Song& song = *g_song;
    const auto now = Clock::now();
    if (now - song.polled < std::chrono::milliseconds(200)) return song;
    song.polled = now;
    try {
        if (!song.manager) {
            if (!song.request) song.request = retro::Manager::RequestAsync();
            if (song.request.Status() != wf::AsyncStatus::Completed) return song;
            song.manager = song.request.GetResults();
        }
        auto session = song.manager.GetCurrentSession();
        song.loaded = session != nullptr;
        if (!session) {
            song.title.clear();
            song.artist.clear();
            song.album.clear();
            song.position = song.length = 0;
            song.playing = false;
            if (song.art) song.artVersion++;
            song.art = nullptr;
            song.thumb = nullptr;
            song.props = nullptr;
            return song;
        }
        song.playing = session.GetPlaybackInfo().PlaybackStatus() ==
                       wmctl::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        const auto t = session.GetTimelineProperties();
        auto seconds = [](wf::TimeSpan span) { return std::chrono::duration<double>(span).count(); };
        song.length = seconds(t.EndTime() - t.StartTime());
        double at = seconds(t.Position() - t.StartTime());
        if (song.playing) at += seconds(std::chrono::duration_cast<wf::TimeSpan>(winrt::clock::now() - t.LastUpdatedTime()));
        song.position = std::max(0.0, song.length > 0 ? std::min(at, song.length) : at);

        if (!song.props) song.props = session.TryGetMediaPropertiesAsync();
        if (song.props.Status() != wf::AsyncStatus::Started) {
            if (song.props.Status() == wf::AsyncStatus::Completed) {
                if (auto p = song.props.GetResults()) {
                    const std::wstring title = p.Title().c_str(), artist = p.Artist().c_str();
                    const bool changed = title != song.title || artist != song.artist;
                    const bool retry = song.artRetry != Clock::time_point{} && now >= song.artRetry;
                    if (changed || retry) {
                        song.artRetry = changed ? now + std::chrono::seconds(2) : Clock::time_point{};
                        if (changed && song.art) {
                            song.art = nullptr;
                            song.artVersion++;
                        }
                        song.thumb = nullptr;
                        if (auto reference = p.Thumbnail()) song.thumb = reference.OpenReadAsync();
                    }
                    song.title = title;
                    song.artist = artist;
                    song.album = p.AlbumTitle().c_str();
                }
            }
            song.props = nullptr;
        }
        if (song.thumb && song.thumb.Status() != wf::AsyncStatus::Started) {
            if (song.thumb.Status() == wf::AsyncStatus::Completed) {
                song.art = wuxm::Imaging::BitmapImage();
                song.art.SetSourceAsync(song.thumb.GetResults());
                song.artVersion++;
            }
            song.thumb = nullptr;
        }
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Built-in song values failed (0x%08X)", (uint32_t)e.code());
        song.props = nullptr;
        song.thumb = nullptr;
    }
    return song;
}

std::wstring Lyric(Song& song, int ahead) {
    if (song.title.empty()) return L"";
    try {
        const std::wstring now = song.artist + L'\x1f' + song.title;
        if (now != song.wordsFor) {
            song.wordsFor = now;
            lyricsw::NewSong(song.words, song.title, song.artist);
        }
        song.words.songLength = song.length;
        if (song.words.searching) lyricsw::StepSearch(song.words);
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Built-in lyrics failed (0x%08X)", (uint32_t)e.code());
    }
    const auto& lines = song.words.lines;
    size_t next = 0;
    while (next < lines.size() && lines[next].first <= song.position + 0.3) next++;
    if (ahead) return next < lines.size() ? lines[next].second : L"";
    return next ? lines[next - 1].second : L"";
}

void ApplyArt(const wux::FrameworkElement& root) {
    auto element = root.FindName(L"media_art");
    if (!element) return;
    Song& song = PollSong();
    if (!song.art) return;
    wuxm::ImageBrush brush;
    brush.ImageSource(song.art);
    brush.Stretch(wuxm::Stretch::UniformToFill);
    if (auto image = element.try_as<wuxc::Image>()) image.Source(song.art);
    else if (auto border = element.try_as<wuxc::Border>()) border.Background(brush);
    else if (auto shape = element.try_as<wuxs::Shape>()) shape.Fill(brush);
}

wuxm::Imaging::BitmapImage LoadImageFile(const std::wstring& path) {
    FILETIME written{};
    if (!GetFileWriteTime(path, written)) return nullptr;
    auto found = g_images.find(path);
    if (found != g_images.end() && !FileTimeChanged(written, found->second.first)) return found->second.second;
    std::vector<BYTE> bytes;
    std::wstring error;
    if (!ReadFileBytes(path, bytes, 64ull * 1024 * 1024, error)) return nullptr;
    try {
        wuxm::Imaging::BitmapImage image;
        image.SetSource(MakeMemoryStream(bytes));
        g_images.insert_or_assign(path, std::make_pair(written, image));
        return image;
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Widget image failed (0x%08X): %s", (uint32_t)e.code(), path.c_str());
        return nullptr;
    }
}

void ApplyFiles(const wux::UIElement& element, const std::wstring& widget) {
    if (!element) return;
    if (auto fe = element.try_as<wux::FrameworkElement>()) {
        const std::wstring tag = winrt::unbox_value_or<winrt::hstring>(fe.Tag(), L"").c_str();
        const std::wstring file = tag.rfind(L"file:", 0) == 0 ? tag.substr(5) : L"";
        if (!file.empty() && file.find_first_of(L"\\/:") == std::wstring::npos) {
            const size_t slash = widget.find_last_of(L'/');
            const std::wstring folder = slash == std::wstring::npos ? L"" : widget.substr(0, slash + 1);
            if (auto source = LoadImageFile(ResolvePath(folder + file))) {
                wuxm::ImageBrush brush;
                brush.ImageSource(source);
                brush.Stretch(wuxm::Stretch::UniformToFill);
                if (auto image = fe.try_as<wuxc::Image>()) image.Source(source);
                else if (auto border = fe.try_as<wuxc::Border>()) border.Background(brush);
                else if (auto shape = fe.try_as<wuxs::Shape>()) shape.Fill(brush);
            }
        }
    }
    if (auto panel = element.try_as<wuxc::Panel>()) {
        for (auto const& child : panel.Children()) ApplyFiles(child, widget);
    } else if (auto border = element.try_as<wuxc::Border>()) {
        ApplyFiles(border.Child(), widget);
    } else if (auto view = element.try_as<wuxc::Viewbox>()) {
        ApplyFiles(view.Child(), widget);
    } else if (auto content = element.try_as<wuxc::ContentControl>()) {
        ApplyFiles(content.Content().try_as<wux::UIElement>(), widget);
    }
}

std::wstring ArtKey(const std::wstring& xaml) {
    if (xaml.find(L"media_art") == std::wstring::npos) return L"";
    return L"\n" + std::to_wstring(PollSong().artVersion);
}

double CpuPercent() {
    static ULONGLONG lastIdle = 0, lastTotal = 0;
    static double percent = 0;
    static Clock::time_point polled{};
    const auto now = Clock::now();
    if (now - polled < std::chrono::seconds(1)) return percent;
    polled = now;
    FILETIME idle, kernel, user;
    if (!GetSystemTimes(&idle, &kernel, &user)) return percent;
    auto value = [](const FILETIME& f) { return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime; };
    const ULONGLONG busyIdle = value(idle), total = value(kernel) + value(user);
    if (lastTotal && total > lastTotal) percent = 100.0 * (1.0 - (double)(busyIdle - lastIdle) / (total - lastTotal));
    lastIdle = busyIdle;
    lastTotal = total;
    return percent = Clamp01(percent / 100) * 100;
}

std::wstring Whole(double v) { return std::to_wstring((long long)std::llround(v)); }

std::wstring Gigabytes(ULONGLONG bytes) {
    wchar_t text[32];
    swprintf_s(text, L"%.1f", bytes / 1073741824.0);
    return text;
}

std::wstring Span(ULONGLONG seconds) {
    const ULONGLONG days = seconds / 86400, hours = seconds / 3600 % 24, minutes = seconds / 60 % 60;
    if (days) return std::to_wstring(days) + L"d " + std::to_wstring(hours) + L"h";
    if (hours) return std::to_wstring(hours) + L"h " + std::to_wstring(minutes) + L"m";
    return std::to_wstring(minutes) + L"m";
}

std::optional<std::wstring> Value(const std::wstring& name) {
    auto is = [&](PCWSTR other) { return name == other; };

    if (is(L"title") || is(L"artist") || is(L"album") || is(L"position") || is(L"duration") ||
        is(L"remaining") || is(L"progress") || is(L"progressfraction") || is(L"status") ||
        is(L"playicon") || is(L"musicvisibility") || is(L"lyric") || is(L"nextlyric")) {
        Song& song = PollSong();
        if (is(L"lyric")) return Lyric(song, 0);
        if (is(L"nextlyric")) return Lyric(song, 1);
        const double done = song.length > 0 ? Clamp01(song.position / song.length) : 0;
        if (is(L"title")) return song.title;
        if (is(L"artist")) return song.artist;
        if (is(L"album")) return song.album;
        if (is(L"progress")) return Whole(done * 100);
        if (is(L"progressfraction")) {
            const int thousandths = (int)std::lround(done * 1000);
            const std::wstring digits = std::to_wstring(1000 + thousandths % 1000).substr(1);
            return std::to_wstring(thousandths / 1000) + L"." + digits;
        }
        if (is(L"musicvisibility")) return std::wstring(song.loaded ? L"Visible" : L"Collapsed");
        if (is(L"playicon")) return std::wstring(song.playing ? L"\uE769" : L"\uE768");
        if (!song.loaded) return std::wstring();
        if (is(L"status")) return std::wstring(song.playing ? L"Playing" : L"Paused");
        if (is(L"position")) return lyricsw::Time(song.position);
        if (is(L"duration")) return lyricsw::Time(song.length);
        return lyricsw::Time(std::max(0.0, song.length - song.position));
    }

    if (is(L"battery") || is(L"batterytime") || is(L"charging") || is(L"power")) {
        SYSTEM_POWER_STATUS power;
        if (!GetSystemPowerStatus(&power)) return std::wstring();
        const bool has = !(power.BatteryFlag & 128) && power.BatteryLifePercent <= 100;
        if (is(L"power")) return std::wstring(power.ACLineStatus == 0 ? L"Battery" : L"AC");
        if (!has) return std::wstring();
        if (is(L"battery")) return std::to_wstring(power.BatteryLifePercent);
        if (is(L"charging")) return std::wstring(power.BatteryFlag & 8 ? L"Charging" : L"");
        return power.BatteryLifeTime == (DWORD)-1 ? std::wstring() : Span(power.BatteryLifeTime);
    }

    if (is(L"cpu")) return Whole(CpuPercent());

    if (is(L"ram") || is(L"ramused") || is(L"ramfree") || is(L"ramtotal")) {
        MEMORYSTATUSEX memory{sizeof(memory)};
        if (!GlobalMemoryStatusEx(&memory)) return std::wstring();
        if (is(L"ram")) return std::to_wstring(memory.dwMemoryLoad);
        if (is(L"ramfree")) return Gigabytes(memory.ullAvailPhys);
        if (is(L"ramtotal")) return Gigabytes(memory.ullTotalPhys);
        return Gigabytes(memory.ullTotalPhys - memory.ullAvailPhys);
    }

    if (is(L"disk") || is(L"diskused") || is(L"diskfree") || is(L"disktotal")) {
        ULARGE_INTEGER available, total, free;
        if (!GetDiskFreeSpaceExW(ContentDir().c_str(), &available, &total, &free) || !total.QuadPart)
            return std::wstring();
        const ULONGLONG used = total.QuadPart - free.QuadPart;
        if (is(L"disk")) return Whole(100.0 * used / total.QuadPart);
        if (is(L"diskused")) return Gigabytes(used);
        if (is(L"diskfree")) return Gigabytes(free.QuadPart);
        return Gigabytes(total.QuadPart);
    }

    if (is(L"network") || is(L"signal")) {
        try {
            auto profile = winrt::Windows::Networking::Connectivity::NetworkInformation::GetInternetConnectionProfile();
            if (!profile) return std::wstring();
            if (is(L"network")) return std::wstring(profile.ProfileName().c_str());
            auto bars = profile.GetSignalBars();
            return bars ? std::to_wstring(bars.Value()) : std::wstring();
        } catch (winrt::hresult_error const&) {
            return std::wstring();
        }
    }

    if (is(L"volume") || is(L"muted")) {
        winrt::com_ptr<IMMDeviceEnumerator> devices;
        winrt::com_ptr<IMMDevice> speaker;
        winrt::com_ptr<IAudioEndpointVolume> volume;
        float level = 0;
        BOOL muted = FALSE;
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                    devices.put_void())) ||
            FAILED(devices->GetDefaultAudioEndpoint(eRender, eMultimedia, speaker.put())) ||
            FAILED(speaker->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, volume.put_void())) ||
            FAILED(volume->GetMasterVolumeLevelScalar(&level)) || FAILED(volume->GetMute(&muted)))
            return std::wstring();
        if (is(L"muted")) return std::wstring(muted ? L"Muted" : L"");
        return Whole(level * 100);
    }

    if (is(L"uptime")) return Span(GetTickCount64() / 1000);
    if (is(L"user") || is(L"computer")) {
        wchar_t text[257] = L"";
        DWORD size = 257;
        if (is(L"user") ? !GetUserNameW(text, &size) : !GetComputerNameW(text, &size)) return std::wstring();
        return std::wstring(text);
    }
    if (is(L"greeting")) {
        SYSTEMTIME now;
        GetLocalTime(&now);
        return std::wstring(now.wHour >= 5 && now.wHour < 12   ? L"Good morning"
                            : now.wHour >= 12 && now.wHour < 18 ? L"Good afternoon"
                                                               : L"Good evening");
    }
    return std::nullopt;
}

std::wstring XamlSafe(const std::wstring& v) {
    std::wstring out = v.rfind(L"{", 0) == 0 ? L"{}" : L"";
    for (wchar_t c : v) {
        if (c == L'&') out += L"&amp;";
        else if (c == L'<') out += L"&lt;";
        else if (c == L'>') out += L"&gt;";
        else if (c == L'"') out += L"&quot;";
        else if (c == L'\'') out += L"&apos;";
        else if (c == L'{') out += L"&#123;";
        else if (c == L'}') out += L"&#125;";
        else if (c >= 32 || c == L'\t' || c == L'\n') out += c;
    }
    return out;
}
}

std::wstring ExpandBuiltins(const std::wstring& in, bool xml) {
    std::wstring out;
    size_t at = 0;
    for (size_t open; (open = in.find(L'{', at)) != std::wstring::npos;) {
        const size_t close = in.find(L'}', open);
        if (close == std::wstring::npos) break;
        std::wstring name = in.substr(open + 1, close - open - 1), fallback;
        const size_t bar = name.find(L'|');
        if (bar != std::wstring::npos) {
            fallback = name.substr(bar + 1);
            name.resize(bar);
        }
        auto value = builtin::Value(name);
        if (!value) {
            out += in.substr(at, open + 1 - at);
            at = open + 1;
            continue;
        }
        out += in.substr(at, open - at);
        if (value->empty()) out += fallback;
        else out += xml ? builtin::XamlSafe(*value) : *value;
        at = close + 1;
    }
    return out + in.substr(at);
}

namespace custom {
std::wstring Escape(const std::wstring& v) {
    std::wstring out = v.rfind(L"{", 0) == 0 ? L"{}" : L"";
    for (wchar_t c : v) {
        if (c == L'&') out += L"&amp;";
        else if (c == L'<') out += L"&lt;";
        else if (c == L'>') out += L"&gt;";
        else if (c == L'"') out += L"&quot;";
        else if (c == L'\'') out += L"&apos;";
        else out += c;
    }
    return out;
}

std::wstring Fill(const std::wstring& xaml, const std::wstring& data) {
    std::vector<std::pair<std::wstring, std::wstring>> values;
    for (size_t at = 0; at < data.size();) {
        const size_t end = std::min(data.find(L'\n', at), data.size());
        std::wstring line = data.substr(at, end - at);
        at = end + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        const size_t eq = line.find(L'=');
        if (eq != std::wstring::npos) values.push_back({line.substr(0, eq), line.substr(eq + 1)});
    }
    std::wstring out;
    size_t at = 0;
    for (size_t open; (open = xaml.find(L'{', at)) != std::wstring::npos;) {
        const bool raw = !xaml.compare(open, 5, L"{raw:");
        const size_t start = open + (raw ? 5 : 6), close = xaml.find(L'}', open);
        if ((!raw && xaml.compare(open, 6, L"{data:")) || close == std::wstring::npos) {
            out += xaml.substr(at, open + 1 - at);
            at = open + 1;
            continue;
        }
        std::wstring key = xaml.substr(start, close - start), value;
        const size_t bar = key.find(L'|');
        if (bar != std::wstring::npos) {
            value = key.substr(bar + 1);
            key.resize(bar);
        }
        for (auto& kv : values) if (kv.first == key) value = kv.second;
        out += xaml.substr(at, open - at) + (raw ? value : Escape(value));
        at = close + 1;
    }
    return out + xaml.substr(at);
}

std::wstring Section(const std::wstring& text, PCWSTR name) {
    const std::wstring open = std::wstring(L"// ==") + name + L"==";
    const std::wstring close = std::wstring(L"// ==/") + name + L"==";
    std::wstring out;
    bool in = false;
    for (size_t at = 0; at < text.size();) {
        const size_t end = std::min(text.find(L'\n', at), text.size());
        std::wstring line = text.substr(at, end - at);
        at = end + 1;
        while (!line.empty() && (line.back() == L'\r' || line.back() == L' ')) line.pop_back();
        const bool opens = !_wcsicmp(line.c_str(), open.c_str());
        if (in && (opens || !_wcsicmp(line.c_str(), close.c_str()))) break;
        if (in) out += line + L"\n";
        else if (opens) in = true;
    }
    return out;
}

bool IsWid(const std::wstring& name) {
    return name.size() > 4 && !_wcsicmp(name.c_str() + name.size() - 4, L".wid");
}

bool SafeName(const std::wstring& name) {
    const size_t slash = name.find(L'/');
    auto part = [](const std::wstring& p) {
        return !p.empty() && p != L"." && p != L".." && p.find_first_of(L"\\/:") == std::wstring::npos;
    };
    return slash == std::wstring::npos ? part(name) : part(name.substr(0, slash)) && part(name.substr(slash + 1));
}

std::wstring DataName(const std::wstring& name) {
    return name.substr(0, name.find_last_of(L'.')) + L".data.txt";
}

winrt::fire_and_forget Media(int action) {
    try {
        auto manager = co_await retro::Manager::RequestAsync();
        auto session = manager.GetCurrentSession();
        if (!session) co_return;
        if (action == 0) session.TrySkipPreviousAsync();
        else if (action == 1) session.TryTogglePlayPauseAsync();
        else session.TrySkipNextAsync();
    } catch (...) {
    }
}

struct Setting { std::wstring type, key, label, fallback, options; };

std::vector<std::wstring> Split(const std::wstring& text, wchar_t by, size_t most = SIZE_MAX) {
    std::vector<std::wstring> out;
    size_t at = 0;
    for (size_t end; out.size() + 1 < most && (end = text.find(by, at)) != std::wstring::npos; at = end + 1) {
        out.push_back(text.substr(at, end - at));
    }
    out.push_back(text.substr(at));
    return out;
}

std::vector<Setting> ReadSettings(const std::wstring& widget) {
    std::vector<Setting> out;
    for (auto& line : Split(Section(widget, L"Settings"), L'\n')) {
        auto f = Split(line, L'|', 5);
        if (f.size() < 4 || f[1].empty() || out.size() >= 30) continue;
        f.resize(5);
        out.push_back({f[0], f[1], f[2], f[3], f[4]});
    }
    return out;
}

std::wstring SettingsName(const std::wstring& name) {
    return name.substr(0, name.find_last_of(L'.')) + L".settings.txt";
}

std::wstring SettingValue(const Setting& setting, const std::wstring& saved) {
    for (auto& line : Split(saved, L'\n')) {
        const size_t eq = line.find(L'=');
        if (eq == std::wstring::npos || line.substr(0, eq) != setting.key) continue;
        std::wstring value = line.substr(eq + 1);
        if (!value.empty() && value.back() == L'\r') value.pop_back();
        return value;
    }
    return setting.fallback;
}

std::wstring ApplySettings(std::wstring xaml, const std::vector<Setting>& settings, const std::wstring& saved) {
    for (auto& setting : settings) {
        std::wstring value = SettingValue(setting, saved);
        if (setting.type == L"toggle") value = value == L"on" ? L"Visible" : L"Collapsed";
        value = Escape(value);
        const std::wstring token = L"{set:" + setting.key + L"}";
        for (size_t i = xaml.find(token); i != std::wstring::npos; i = xaml.find(token, i + value.size())) {
            xaml.replace(i, token.size(), value);
        }
    }
    return xaml;
}

std::wstring WidXaml(const std::wstring& name, const std::wstring& widget) {
    std::wstring none;
    return ApplySettings(Section(widget, L"WidgetXAML"), ReadSettings(widget),
                         ReadTextFileUtf8(ResolvePath(SettingsName(name)), none));
}

void Wire(const wux::FrameworkElement& root) {
    PCWSTR names[] = {L"media_prev", L"media_playpause", L"media_next"};
    for (int i = 0; i < 3; i++) {
        auto element = root.FindName(names[i]).try_as<wux::UIElement>();
        if (!element) continue;
        element.PointerPressed([i](auto&&, auto&& e) {
            e.Handled(true);
            Media(i);
        });
        element.Tapped([](auto&&, auto&& e) { e.Handled(true); });
    }
}

void Animate(const wux::FrameworkElement& root, std::chrono::steady_clock::time_point since) {
    root.Loaded([since](auto&& sender, auto&&) {
        try {
            const auto resources = sender.template as<wux::FrameworkElement>().Resources();
            const auto key = winrt::box_value(L"animation");
            if (!resources.HasKey(key)) return;
            auto board = resources.Lookup(key).template try_as<wuxm::Animation::Storyboard>();
            if (!board) return;
            board.Begin();
            board.Seek(std::chrono::duration_cast<wf::TimeSpan>(std::chrono::steady_clock::now() - since));
        } catch (winrt::hresult_error const& e) {
            DiagLog(L"Widget animation failed (0x%08X)", (uint32_t)e.code());
        }
    });
}

struct Reactive {
    struct Part {
        wux::UIElement element{nullptr};
        wuxm::CompositeTransform move{nullptr};
        std::wstring mode;
        double amount = 0;
        int band = 0;
    };
    static constexpr int kBands = 48;
    wux::DispatcherTimer timer;
    winrt::event_token tick{};
    sound::Source audio;
    double level[kBands] = {};
    std::vector<Part> parts;
    wuxm::SolidColorBrush albumSolid{nullptr};
    wuxm::LinearGradientBrush albumBars{nullptr};
    viz::Ui art;
    ~Reactive() {
        if (tick) {
            timer.Stop();
            timer.Tick(tick);
        }
    }

    void Paint() {
        if (!albumSolid && !albumBars) return;
        viz::Cover(art);
        if (art.cover.albumColors.empty()) return;
        const auto colors = retro::Colors(art.cover.albumColors);
        const uint32_t a = colors[7], b = colors[4];
        const uint32_t light = ((a & 0xFEFEFE) >> 1) + 0x7F7F7F;
        if (albumSolid && albumSolid.Color() != viz::Rgb(a)) albumSolid.Color(viz::Rgb(a));
        if (!albumBars) return;
        for (auto const& stop : albumBars.GradientStops()) {
            const auto color = viz::Rgb(stop.Offset() < 0.3 ? b : stop.Offset() < 0.5 ? light : a);
            if (stop.Color() != color) stop.Color(color);
        }
    }

    void Apply() {
        double total = 0;
        for (double v : level) total += v;
        for (auto& part : parts) {
            const double v = std::clamp(part.band < 0 ? total / kBands : level[part.band], 0.0, 1.0);
            if (part.mode == L"grow") {
                const auto box = part.element.as<wux::FrameworkElement>();
                const float w = (float)box.Width(), h = (float)box.Height();
                if (!(w > 0 && h > 0)) continue;
                const float shown = h * (float)std::clamp(std::max(v, part.amount), 0.0, 1.0);
                wuxm::RectangleGeometry clip;
                clip.Rect({0, h - shown, w, shown});
                part.element.Clip(clip);
            } else if (part.mode == L"opacity") part.element.Opacity(v);
            else if (part.mode == L"rotate") part.move.Rotation(v * part.amount);
            else if (part.mode == L"lift") part.move.TranslateY(-v * part.amount);
            else if (part.mode == L"xy") {
                part.move.ScaleX(1 + v * part.amount);
                part.move.ScaleY(1 + v * part.amount);
            } else if (part.mode == L"x") part.move.ScaleX(std::max(0.03, v));
            else part.move.ScaleY(std::max(0.03, v));
        }
    }

    void Frame() {
        double now[kBands];
        audio.Bands(now, kBands);
        const bool heard = audio.audible && GetTickCount64() - audio.audible < 2000;
        for (int i = 0; i < kBands; i++) {
            const double target = heard ? now[i] : 0;
            level[i] += (target - level[i]) * (target > level[i] ? 0.8 : 0.3);
        }
        Apply();
        Paint();
    }

    void Add(const wux::FrameworkElement& element, int band) {
        Part part;
        part.element = element;
        part.band = band;
        part.mode = winrt::unbox_value_or<winrt::hstring>(element.Tag(), L"y").c_str();
        double amount = 0;
        const size_t colon = part.mode.find(L':');
        if (colon != std::wstring::npos) {
            amount = wcstod(part.mode.c_str() + colon + 1, nullptr);
            part.mode.resize(colon);
        }
        part.amount = amount ? amount : part.mode == L"rotate" ? 360 : part.mode == L"lift" ? 20 : part.mode == L"grow" ? 0.2 : 0.5;
        if (part.mode != L"opacity" && part.mode != L"grow") {
            part.move = wuxm::CompositeTransform();
            element.RenderTransform(part.move);
        }
        parts.push_back(part);
    }
};

void React(const wux::FrameworkElement& root, std::shared_ptr<clockkit::ArtState>& state) {
    std::vector<wux::FrameworkElement> found;
    for (int i = 0; i < 128; i++) {
        auto element = root.FindName(L"viz_" + winrt::to_hstring(i)).try_as<wux::FrameworkElement>();
        if (!element) break;
        found.push_back(element);
    }
    auto whole = root.FindName(L"viz_level").try_as<wux::FrameworkElement>();
    if (found.empty() && !whole) {
        state->react.reset();
        return;
    }
    auto live = std::static_pointer_cast<Reactive>(state->react);
    if (!live) {
        live = std::make_shared<Reactive>();
        state->react = live;
        std::weak_ptr<Reactive> weak = live;
        live->timer.Interval(std::chrono::milliseconds(33));
        live->tick = live->timer.Tick([weak](auto&&, auto&&) {
            if (auto self = weak.lock()) {
                try {
                    self->Frame();
                } catch (winrt::hresult_error const& e) {
                    DiagLog(L"Widget visualizer failed (0x%08X)", (uint32_t)e.code());
                    self->timer.Stop();
                }
            }
        });
        live->timer.Start();
    }
    live->parts.clear();
    const int count = (int)found.size(), last = Reactive::kBands - 1;
    const auto resources = root.Resources();
    auto resource = [&](PCWSTR key) {
        const auto boxed = winrt::box_value(key);
        return resources.HasKey(boxed) ? resources.Lookup(boxed) : wf::IInspectable{nullptr};
    };
    live->albumSolid = resource(L"album_a").try_as<wuxm::SolidColorBrush>();
    live->albumBars = resource(L"album_bars").try_as<wuxm::LinearGradientBrush>();
    for (int i = 0; i < count; i++) live->Add(found[i], count > 1 ? i * last / (count - 1) : 0);
    if (whole) live->Add(whole, -1);
    live->Apply();
    live->Paint();
}

void Show(const wuxc::StackPanel& panel, std::shared_ptr<clockkit::ArtState>& state, double px,
          const std::wstring& name) {
    if (!state) state = std::make_shared<clockkit::ArtState>();
    if (state->animSince == std::chrono::steady_clock::time_point{}) state->animSince = std::chrono::steady_clock::now();
    std::wstring xaml, error, noData;
    if (SafeName(name)) xaml = ReadTextFileUtf8(ResolvePath(name), error);
    else error = L"use a file in the content folder";
    if (error.empty() && IsWid(name)) xaml = WidXaml(name, xaml);
    if (error.empty()) {
        xaml = Fill(ExpandClock(xaml, true), ReadTextFileUtf8(ResolvePath(DataName(name)), noData));
    } else {
        xaml = L"error: " + error;
    }
    const std::wstring key = xaml + builtin::ArtKey(xaml);
    if (key == state->custom) return;
    state->custom = key;
    wux::FrameworkElement root{nullptr};
    if (error.empty()) {
        try {
            root = wux::Markup::XamlReader::Load(xaml).try_as<wux::FrameworkElement>();
            if (!root) error = L"the top element must be visible, such as Grid or Canvas";
        } catch (winrt::hresult_error const& e) {
            error = e.message().c_str();
        }
    }
    panel.Children().Clear();
    if (root) Animate(root, state->animSince);
    if (!root) {
        wuxc::TextBlock text;
        text.Text(name + L": " + error);
        panel.Children().Append(text);
        return;
    }
    wuxc::Viewbox view;
    view.Width(px * 14);
    view.Child(root);
    panel.Children().Append(view);
    if (auto slot = root.FindName(L"viz_bars").try_as<wuxc::Border>()) {
        uint32_t rgb = 0xFFFFFF;
        if (auto brush = slot.BorderBrush().try_as<wuxm::SolidColorBrush>()) {
            const auto c = brush.Color();
            rgb = (c.R << 16) | (c.G << 8) | c.B;
        }
        WCHAR look[48];
        swprintf_s(look, L"0,%06X,%06X,0,100,50", rgb, rgb);
        if (state->vizLook != look) {
            state->vizLook = look;
            state->retro.reset();
        }
        if (state->vizSlot) state->vizSlot.Child(nullptr);
        if (!state->vizHost) state->vizHost = wuxc::StackPanel();
        state->vizSlot = slot;
        viz::Show(state->vizHost, state, slot.Width() / 14, state->vizLook);
        slot.Child(state->vizHost);
    }
    React(root, state);
    builtin::ApplyArt(root);
    builtin::ApplyFiles(root, name);
    Wire(root);
}
}

void BuildArtClock(const wuxc::StackPanel& panel, const std::wstring& shown, double px, const WidgetSpec& spec,
                   std::shared_ptr<clockkit::ArtState>& state) {
    size_t close = shown.find(L'}');
    std::wstring kind = shown.substr(1, close - 1), time = shown.substr(close + 1);
    const wu::Color color = ParseArgbHex(spec.color);
    Look look = clockkit::ResolveLook(spec.look);
    look.clear = IsClear(spec.color);
    std::optional<wu::Color> tint;
    if (!look.clear && HasOwnColor(spec.color, spec.colorSet)) tint = color;
    if (kind == L"spotify") {
        spot::Show(panel, state, px, ParseTune(spec.player), spec.retro,
                   spec.autoColor, spec.sharp);
        return;
    }
    if (kind == L"xaml") {
        custom::Show(panel, state, px, time);
        return;
    }
    if (kind == L"viz") {
        viz::Show(panel, state, px, spec.retro);
        return;
    }
    if (kind == L"retro") {
        retro::Show(panel, state, px, spec.retro, spec.sharp, ParseTune(spec.player));
        return;
    }
    if (kind == L"lyrics") {
        if (!state) state = std::make_shared<clockkit::ArtState>();
        if (!state->lyrics) state->lyrics = lyricsw::Build(panel, px, spec.retro, spec.sharp, spec.lines,
                                                     spec.autoColor, spec.hidden,
                                                     ParseTune(spec.player));
        return;
    }
    if (kind == L"neon") {
        clockkit::ShowHudArt(panel, state, time, px, tint, look);
        return;
    }
    if (kind == L"clearline") {
        clockkit::ShowClearlineArt(panel, state, time, px, tint, spec.glass, look);
        return;
    }
    if (kind == L"terminal") {
        clockkit::ShowTerminalArt(panel, state, time, px, tint, look);
        return;
    }
    if (kind == L"stencil" || kind == L"rails" || kind == L"tall") {
        const std::wstring style = kind == L"rails" ? L"glassPinstripe"
                                   : kind == L"tall" ? L"glassTower" : L"glassCutout";
        clockkit::ShowVectorArt(panel, state, style, time, px, color, spec.glass, look);
        return;
    }
    panel.Children().Clear();

    if (kind == L"flip" || kind == L"flipdark") {
        bool dark = kind == L"flipdark";
        panel.Spacing(px * 0.12);
        for (size_t start = 0; start <= time.size();) {
            size_t end = time.find(L':', start);
            if (end == std::wstring::npos) end = time.size();
            wuxc::Grid card;
            card.Width(px * 1.18);
            card.Height(px * 1.2);
            wuxc::Border back;
            back.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(px * 0.11));
            back.Background(wuxm::SolidColorBrush(dark ? wu::ColorHelper::FromArgb(242, 14, 14, 14)
                                                       : wu::ColorHelper::FromArgb(50, 255, 255, 255)));
            back.Opacity(look.Of(kCard));
            card.Children().Append(back);
            wuxc::TextBlock digits;
            digits.Text(time.substr(start, end - start));
            digits.FontSize(px * 0.85);
            digits.FontFamily(wuxm::FontFamily(L"Segoe UI"));
            digits.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
            digits.Foreground(wuxm::SolidColorBrush(dark ? tint.value_or(wu::ColorHelper::FromArgb(255, 185, 185, 185))
                                                         : color));
            digits.HorizontalAlignment(wux::HorizontalAlignment::Center);
            digits.VerticalAlignment(wux::VerticalAlignment::Center);
            digits.Opacity(look.Of(kDigits));
            card.Children().Append(digits);
            wuxs::Rectangle seam;
            seam.Height(std::max(2.0, px * 0.012));
            seam.VerticalAlignment(wux::VerticalAlignment::Center);
            seam.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(dark ? 255 : 110, 0, 0, 0)));
            seam.Opacity(look.Of(kCard));
            card.Children().Append(seam);
            panel.Children().Append(card);
            start = end + 1;
        }
        return;
    }
}

bool IsArtClock(const std::wstring& text) {
    for (PCWSTR tag : {L"{stencil}", L"{rails}", L"{tall}", L"{flip}", L"{flipdark}", L"{neon}", L"{clearline}", L"{terminal}", L"{retro}", L"{lyrics}", L"{spotify}", L"{viz}", L"{xaml}"}) {
        if (text.rfind(tag, 0) == 0) return true;
    }
    return false;
}

bool ClockKitActive() { return clockkit::g_settings.clockStyle != L"defaultOnly"; }

void RemoveKitClock() {
    clockkit::RemoveActiveClockElement();
    clockkit::ResetClockElementReferences();
}

void OrderKitClock() {
    auto children = g_lockRootGrid.Children();
    uint32_t clockAt = 0, at = 0;
    if (!clockkit::g_activeClockElement || !children.IndexOf(clockkit::g_activeClockElement, clockAt)) return;
    for (size_t i = 0; i < g_runtime.size() && i < g_specs.size(); i++) {
        auto box = g_runtime[i].container;
        if (!box || !children.IndexOf(box, at)) continue;
        if (g_specs[i].behind && at > clockAt) {
            children.RemoveAt(at);
            children.InsertAt(clockAt++, box);
        } else if (!g_specs[i].behind && at < clockAt) {
            children.RemoveAt(at);
            children.Append(box);
            clockAt--;
        }
    }
}

void TickKitClock() {
    if (!ClockKitActive() || !g_lockRootGrid) return;
    try {
        if (clockkit::g_lockRootGrid != g_lockRootGrid) {
            RemoveKitClock();
            clockkit::g_lockRootGrid = g_lockRootGrid;
        }
        if (!clockkit::g_activeClockElement) {
            clockkit::g_timeCache.Invalidate();
            clockkit::g_activeClockElement = clockkit::BuildClockElement();
            if (clockkit::g_activeClockElement) g_lockRootGrid.Children().Append(clockkit::g_activeClockElement);
        }
        OrderKitClock();
        clockkit::UpdateTimeAndDate();
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Styled clock error: %s", e.message().c_str());
    }
}

void BuildWidget(const WidgetSpec& spec, WidgetRuntime& rt, const Metrics& m) {
    wuxc::Grid container;
    int boxW = 0;
    int boxH = 0;
    double fontPx = g_settings.fontSize;

    if (spec.legacy) {
        boxW = g_settings.boxWidth;
        boxH = g_settings.boxHeight;
    }

    bool placedByFraction = spec.fractional && m.winW >= 1 && m.winH >= 1;
    if (placedByFraction) {
        container.HorizontalAlignment(wux::HorizontalAlignment::Center);
        container.VerticalAlignment(wux::VerticalAlignment::Center);
        container.Margin({0, 0, 0, 0});

        wuxm::CompositeTransform place;
        place.Rotation(spec.rot);
        place.TranslateX(spec.x * m.winW - m.gridX - m.gridW / 2);
        place.TranslateY(spec.y * m.winH - m.gridY - m.gridH / 2);
        container.RenderTransformOrigin(wf::Point{0.5f, 0.5f});
        container.RenderTransform(place);

        container.IsHitTestVisible(false);

        if (spec.w > 0) boxW = (int)(spec.w * m.winW);
        if (spec.h > 0) boxH = (int)(spec.h * m.winH);
        if (!spec.legacy) fontPx = std::max(6.0, spec.fontFrac * m.winH);

        DiagLog(L"Placement: window %dx%d, grid %dx%d at (%d,%d), widget at %d,%d percent.",
               (int)m.winW, (int)m.winH, (int)m.gridW, (int)m.gridH, (int)m.gridX,
               (int)m.gridY, (int)(spec.x * 100), (int)(spec.y * 100));
    } else if (spec.legacy) {
        container.HorizontalAlignment(
            g_settings.hAlign == HAlign::Left ? wux::HorizontalAlignment::Left :
            g_settings.hAlign == HAlign::Right ? wux::HorizontalAlignment::Right :
                                                  wux::HorizontalAlignment::Center);
        container.VerticalAlignment(
            g_settings.vAlign == VAlign::Top ? wux::VerticalAlignment::Top :
            g_settings.vAlign == VAlign::Center ? wux::VerticalAlignment::Center :
                                                   wux::VerticalAlignment::Bottom);
        container.Margin({(double)g_settings.marginX, (double)g_settings.marginY,
                           (double)g_settings.marginX, (double)g_settings.marginY});
        if (g_settings.offsetX != 0 || g_settings.offsetY != 0) {
            wuxm::TranslateTransform shift;
            shift.X((double)g_settings.offsetX);
            shift.Y((double)g_settings.offsetY);
            container.RenderTransform(shift);
        }
    } else {
        return;
    }

    rt.text = wuxc::TextBlock();
    rt.text.FontSize(fontPx);
    if (!spec.font.empty()) rt.text.FontFamily(wuxm::FontFamily(spec.font));
    rt.text.TextWrapping(wux::TextWrapping::Wrap);
    if (!spec.legacy) rt.text.TextAlignment(wux::TextAlignment::Center);
    rt.text.Foreground(wuxm::SolidColorBrush(ParseArgbHex(spec.color)));
    rt.text.Visibility(spec.type == ContentType::Text ? wux::Visibility::Visible
                                                      : wux::Visibility::Collapsed);
    if (boxW > 0) rt.text.Width(boxW);
    container.Children().Append(rt.text);
    rt.fontPx = fontPx;
    rt.art = nullptr;
    rt.artShown.clear();
    rt.artState = nullptr;
    if (spec.file.empty() && IsArtClock(spec.text)) {
        rt.art = wuxc::StackPanel();
        rt.art.Tag(winrt::box_value(winrt::hstring(spec.anim)));
        rt.art.Orientation(wuxc::Orientation::Horizontal);
        rt.art.HorizontalAlignment(wux::HorizontalAlignment::Center);
        container.Children().Append(rt.art);
        if (spec.text.rfind(L"{retro}", 0) == 0 || spec.text.rfind(L"{lyrics}", 0) == 0 ||
            spec.text.rfind(L"{spotify}", 0) == 0 || spec.text.rfind(L"{xaml}", 0) == 0) {
            container.IsHitTestVisible(true);
            container.Opacity(spec.opacity / 100.0);
        }
    }

    if (spec.type == ContentType::Image) {
        rt.image = wuxc::Image();
        rt.image.Stretch(spec.stretch ? wuxm::Stretch::Fill : wuxm::Stretch::Uniform);
        if (boxW > 0) rt.image.Width(boxW);
        if (boxH > 0) rt.image.Height(boxH);
        container.Children().Append(rt.image);
    } else if (spec.type == ContentType::Video) {
        rt.video = wuxc::MediaPlayerElement();
        rt.video.AreTransportControlsEnabled(false);
        rt.video.Stretch(spec.stretch ? wuxm::Stretch::Fill : wuxm::Stretch::Uniform);
        if (boxW > 0) rt.video.Width(boxW);
        if (boxH > 0) rt.video.Height(boxH);
        container.Children().Append(rt.video);
    }

    if (spec.opacity < 100 && (!rt.art || spec.text.rfind(L"{viz}", 0) == 0 || spec.text.rfind(L"{xaml}", 0) == 0)) container.Opacity(spec.opacity / 100.0);
    rt.container = container;
}

void ShowError(WidgetRuntime& rt, const std::wstring& message) {
    if (rt.image) rt.image.Visibility(wux::Visibility::Collapsed);
    if (rt.video) rt.video.Visibility(wux::Visibility::Collapsed);
    rt.text.Visibility(wux::Visibility::Visible);
    rt.text.Text(L"Lock widget: " + message);
}

void ReloadWidget(const WidgetSpec& spec, WidgetRuntime& rt) {
    std::wstring path = spec.file.empty() ? L"" : ResolvePath(spec.file);
    std::wstring error;

    switch (spec.type) {
        case ContentType::Text: {
            rt.text.Visibility(wux::Visibility::Visible);
            if (spec.file.empty()) {
                if (rt.art) {
                    rt.text.Visibility(wux::Visibility::Collapsed);
                    rt.artShown = ExpandClock(spec.text);
                    BuildArtClock(rt.art, rt.artShown, rt.fontPx, spec, rt.artState);
                } else {
                    rt.text.Text(ExpandClock(spec.text));
                }
                break;
            }
            std::wstring text = ReadTextFileUtf8(path, error);
            if (spec.legacy && error.rfind(L"File not found", 0) == 0) {
                rt.text.Visibility(wux::Visibility::Collapsed);
            } else if (!error.empty()) {
                ShowError(rt, error);
            } else {
                rt.text.Text(text.empty() ? L"(no content)" : text);
            }
            break;
        }
        case ContentType::Image: {
            if (!rt.image) break;
            std::vector<BYTE> bytes;
            if (!ReadFileBytes(path, bytes, 64ull * 1024 * 1024, error)) {
                ShowError(rt, error);
                break;
            }
            try {
                rt.stream = MakeMemoryStream(bytes);
                wuxi::BitmapImage bmp;
                rt.imageOp = bmp.SetSourceAsync(rt.stream);
                rt.image.Source(bmp);
                rt.image.Visibility(wux::Visibility::Visible);
                rt.text.Visibility(wux::Visibility::Collapsed);
                DiagLog(L"Image loaded: %s (%u bytes).", spec.file.c_str(), (unsigned)bytes.size());
            } catch (winrt::hresult_error const& e) {
                DiagLog(L"Image load failed: %s", e.message().c_str());
                ShowError(rt, L"image load failed: " + std::wstring(e.message().c_str()));
            }
            break;
        }
        case ContentType::Video: {
            if (!rt.video) break;
            std::vector<BYTE> bytes;
            if (!ReadFileBytes(path, bytes, 256ull * 1024 * 1024, error)) {
                ShowError(rt, error);
                break;
            }
            try {
                rt.stream = MakeMemoryStream(bytes);
                auto source = wmc::MediaSource::CreateFromStream(rt.stream, VideoMimeType(spec.ext));
                rt.video.Source(source.as<wmp::IMediaPlaybackSource>());
                rt.video.AutoPlay(true);
                auto player = rt.video.MediaPlayer();
                if (player) {
                    player.CommandManager().IsEnabled(false);
                    player.IsLoopingEnabled(true);
                    player.IsMuted(spec.mute);
                }
                rt.video.Visibility(wux::Visibility::Visible);
                rt.text.Visibility(wux::Visibility::Collapsed);
                DiagLog(L"Video loaded: %s (%u bytes).", spec.file.c_str(), (unsigned)bytes.size());
            } catch (winrt::hresult_error const& e) {
                DiagLog(L"Video load failed: %s", e.message().c_str());
                ShowError(rt, L"video load failed: " + std::wstring(e.message().c_str()));
            }
            break;
        }
    }
}

bool FindClockText(const wux::DependencyObject& node, wux::DependencyObject& out, int depth) {
    if (!node || depth > 60 || IsOurWidget(node)) return false;
    if (auto tb = node.try_as<wuxc::TextBlock>()) {
        try {
            if (tb.Visibility() == wux::Visibility::Visible && tb.ActualWidth() > 0 &&
                tb.FontSize() >= 40) {
                out = tb;
                return true;
            }
        } catch (...) {
        }
    }
    int count = 0;
    try {
        count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        try {
            if (FindClockText(wuxm::VisualTreeHelper::GetChild(node, i), out, depth + 1)) return true;
        } catch (...) {
        }
    }
    return false;
}

int FindClockChildIndex() {
    wux::DependencyObject node{nullptr};
    if (!g_lockRootGrid || !FindClockText(g_lockRootGrid, node, 0)) return -1;
    for (int guard = 0; node && guard < 100; guard++) {
        auto parent = wuxm::VisualTreeHelper::GetParent(node);
        if (parent == g_lockRootGrid) {
            uint32_t idx = 0;
            auto element = node.try_as<wux::UIElement>();
            if (element && g_lockRootGrid.Children().IndexOf(element, idx)) return (int)idx;
            return -1;
        }
        node = parent;
    }
    return -1;
}

void RemoveAllWidgets() {
    builtin::Reset();
    for (auto& rt : g_runtime) {
        if (g_lockRootGrid && rt.container) {
            try {
                uint32_t idx;
                if (g_lockRootGrid.Children().IndexOf(rt.container, idx)) {
                    g_lockRootGrid.Children().RemoveAt(idx);
                }
            } catch (...) {
            }
        }
    }
    g_runtime.clear();
}


struct ScanResult {
    wuxc::Grid root{nullptr};
    wuxc::Grid firstGrid{nullptr};
    std::vector<wux::FrameworkElement> widgetElements;
    std::vector<wux::FrameworkElement> all;
};

void ScanNode(const wux::DependencyObject& node, ScanResult& result, int depth) {
    if (!node || depth > 96) return;
    if (IsOurWidget(node)) return;

    if (auto element = node.try_as<wux::FrameworkElement>()) {
        result.all.push_back(element);
        auto name = element.Name();
        if (name == L"LockRootGrid" && !result.root) {
            if (auto grid = element.try_as<wuxc::Grid>()) {
                result.root = grid;
            }
        } else if (name == L"AdaptiveCardDetailContainer" ||
                   name == L"DetailTextPanel" ||
                   name == L"LockWidgetCanvas") {
            result.widgetElements.push_back(element);
        }

        if (!result.firstGrid && depth <= 6) {
            if (auto grid = element.try_as<wuxc::Grid>()) {
                result.firstGrid = grid;
            }
        }
    }

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < childCount; i++) {
        try {
            ScanNode(wuxm::VisualTreeHelper::GetChild(node, i), result, depth + 1);
        } catch (...) {
        }
    }
}


bool IsApplied(const wux::FrameworkElement& el) {
    for (auto& a : g_applied) {
        if (a.el == el) return true;
    }
    return false;
}

bool ContainsNoCase(std::wstring hay, std::wstring needle) {
    for (auto& c : hay) c = (wchar_t)towlower(c);
    for (auto& c : needle) c = (wchar_t)towlower(c);
    return hay.find(needle) != std::wstring::npos;
}

wux::FrameworkElement ClimbToButton(const wux::FrameworkElement& el) {
    wux::DependencyObject node = el;
    for (int i = 0; i < 8; i++) {
        node = wuxm::VisualTreeHelper::GetParent(node);
        if (!node) break;
        if (auto button = node.try_as<wuxp::ButtonBase>()) return button;
    }
    return el;
}

std::vector<std::pair<wux::UIElement, wuxm::RectangleGeometry>> g_clips;

void LiftClips(const wux::FrameworkElement& el) {
    wux::DependencyObject n = el;
    for (int i = 0; i < 14 && n; i++) {
        n = wuxm::VisualTreeHelper::GetParent(n);
        auto ui = n.try_as<wux::UIElement>();
        if (!ui) continue;
        try {
            auto clip = ui.Clip();
            if (clip) {
                g_clips.push_back({ui, clip});
                ui.Clip(nullptr);
            }
        } catch (...) {
        }
    }
}

struct StatusCache {
    wuxc::Grid root{nullptr};
    wux::FrameworkElement net{nullptr};
    wux::FrameworkElement bat{nullptr};
    wux::FrameworkElement pct{nullptr};
    bool byName = false;
};
StatusCache g_status;

AppliedElement* FindApplied(const wux::FrameworkElement& el) {
    for (auto& a : g_applied) {
        if (a.el == el) return &a;
    }
    return nullptr;
}

bool IsDescendantOf(const wux::FrameworkElement& el, const wux::FrameworkElement& anc);

void HardHide(const wux::FrameworkElement& el) {
    auto ap = FindApplied(el);
    if (ap && !ap->hard) {
        try {
            ap->hard = true;
            if (!ap->faded) ap->opacity = el.Opacity();
            ap->hitTest = el.IsHitTestVisible();
            ap->clip = el.Clip();
            if (auto tb = el.try_as<wuxc::TextBlock>()) ap->fg = tb.Foreground();
        } catch (...) {
        }
    }
    try {
        if (el.Visibility() != wux::Visibility::Collapsed) el.Visibility(wux::Visibility::Collapsed);
        if (el.Opacity() != 0) el.Opacity(0);
        el.IsHitTestVisible(false);
    } catch (...) {
    }
    try {
        bool empty = false;
        if (auto clip = el.Clip()) {
            auto r = clip.Rect();
            empty = r.Width <= 0 && r.Height <= 0;
        }
        if (!empty) {
            wuxm::RectangleGeometry g;
            g.Rect(wf::Rect{0.0f, 0.0f, 0.0f, 0.0f});
            el.Clip(g);
        }
    } catch (...) {
    }
    try {
        if (auto tb = el.try_as<wuxc::TextBlock>()) {
            bool clear = false;
            if (auto fg = tb.Foreground()) {
                if (auto sb = fg.try_as<wuxm::SolidColorBrush>()) clear = sb.Color().A == 0;
            }
            if (!clear) {
                tb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
            }
        }
    } catch (...) {
    }
}

void ApplyToTargets(const std::vector<wux::FrameworkElement>& targets, const ElementSpec& spec,
                    const Metrics& m, const wux::UIElement& content) {
    std::vector<wux::FrameworkElement> list;
    for (auto& t : targets) {
        bool dup = false;
        for (auto& u : list) {
            if (u == t) {
                dup = true;
                break;
            }
        }
        if (!dup) list.push_back(t);
    }
    {
        std::vector<wux::FrameworkElement> flat;
        for (auto& el : list) {
            bool inside = false;
            for (auto& o : list) {
                if (o != el && IsDescendantOf(el, o)) {
                    inside = true;
                    break;
                }
            }
            if (!inside) flat.push_back(el);
        }
        list = flat;
    }
    for (auto& el : list) {
        if (!FindApplied(el)) {
            g_applied.push_back(AppliedElement{el, el.Visibility(), el.RenderTransform()});
        }
    }

    if (spec.hide) {
        for (auto& el : list) HardHide(el);
        return;
    }
    const bool nativeClock = spec.match == L"@clock" || spec.match == L"@date";
    if (spec.opacity < 100 && !(nativeClock && ClockKitActive())) {
        for (auto& el : list) {
            auto ap = FindApplied(el);
            if (!ap->faded) {
                ap->opacity = el.Opacity();
                ap->faded = true;
            }
            el.Opacity(ap->opacity * spec.opacity / 100.0);
        }
    }
    if (!spec.move || m.winW < 1 || m.winH < 1 || list.empty()) return;

    double l = 1e9, t = 1e9, r = -1e9, b = -1e9;
    for (auto& el : list) {
        el.RenderTransform(FindApplied(el)->tr);
        if (el.ActualWidth() < 1 || el.ActualHeight() < 1) continue;
        auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
        l = std::min(l, (double)o.X);
        t = std::min(t, (double)o.Y);
        r = std::max(r, o.X + el.ActualWidth());
        b = std::max(b, o.Y + el.ActualHeight());
    }
    if (r < l || b < t) return;

    double gw = r - l, gh = b - t;
    double cx = spec.x * m.winW + spec.shiftX, cy = spec.y * m.winH;
    if (gw < m.winW) cx = std::min(std::max(cx, gw / 2), m.winW - gw / 2);
    if (gh < m.winH) cy = std::min(std::max(cy, gh / 2), m.winH - gh / 2);
    double dx = cx - (l + r) / 2;
    double dy = cy - (t + b) / 2;

    static int movedLogs = 0;
    if (movedLogs++ < 24) {
        DiagLog(L"Moving %d element(s) [%s]: group %dx%d at (%d,%d) shifted by (%d,%d), target center (%d,%d) of %dx%d.",
               (int)list.size(), spec.match.c_str(), (int)gw, (int)gh, (int)l, (int)t, (int)dx, (int)dy,
               (int)cx, (int)cy, (int)m.winW, (int)m.winH);
    }

    for (auto& el : list) {
        FindApplied(el)->dx = dx;
        FindApplied(el)->dy = dy;
        LiftClips(el);
        wuxm::TranslateTransform shift;
        shift.X(dx);
        shift.Y(dy);
        auto orig = FindApplied(el)->tr;
        if (orig) {
            try {
                wuxm::TransformGroup group;
                group.Children().Append(orig);
                group.Children().Append(shift);
                el.RenderTransform(group);
            } catch (...) {
                el.RenderTransform(shift);
            }
        } else {
            el.RenderTransform(shift);
        }
    }
}

bool MirrorTargets(const ScanResult& scan, const std::vector<wux::FrameworkElement>& targets,
                   const ElementSpec& spec, const Metrics& m, const wux::UIElement& content) {
    if (targets.empty() || !spec.move || m.winW < 1 || m.winH < 1 || !g_lockRootGrid) return false;
    try {
        double l = 1e9, t = 1e9, r = -1e9, b = -1e9;
        for (auto& el : targets) {
            if (el.ActualWidth() < 1 || el.ActualHeight() < 1) continue;
            auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            l = std::min(l, (double)o.X);
            t = std::min(t, (double)o.Y);
            r = std::max(r, o.X + el.ActualWidth());
            b = std::max(b, o.Y + el.ActualHeight());
        }
        if (r < l || b < t) return false;

        double gw = r - l, gh = b - t;
        double cx = spec.x * m.winW + spec.shiftX, cy = spec.y * m.winH;
        if (gw < m.winW) cx = std::min(std::max(cx, gw / 2), m.winW - gw / 2);
        if (gh < m.winH) cy = std::min(std::max(cy, gh / 2), m.winH - gh / 2);
        double dx = cx - (l + r) / 2;
        double dy = cy - (t + b) / 2;

        bool have = false;
        if (g_mirrorCanvas) {
            uint32_t idx = 0;
            have = g_lockRootGrid.Children().IndexOf(g_mirrorCanvas, idx);
        }
        if (!have) {
            g_mirrorCopies.clear();
            wuxc::Canvas canvas;
            canvas.Name(L"LWStatusMirror");
            canvas.IsHitTestVisible(false);
            g_lockRootGrid.Children().Append(canvas);
            g_mirrorCanvas = canvas;
        }

        MirrorCopies* mine = nullptr;
        for (auto& e : g_mirrorCopies) {
            if (e.key == spec.match) {
                mine = &e;
                break;
            }
        }
        if (!mine) {
            g_mirrorCopies.push_back(MirrorCopies{spec.match, {}});
            mine = &g_mirrorCopies.back();
        }
        for (auto& tb : mine->tbs) {
            uint32_t idx = 0;
            if (g_mirrorCanvas.Children().IndexOf(tb, idx)) g_mirrorCanvas.Children().RemoveAt(idx);
        }
        mine->tbs.clear();

        std::vector<wuxc::TextBlock> made;
        for (auto& el : scan.all) {
            auto src = el.try_as<wuxc::TextBlock>();
            if (!src || src.Text().empty()) continue;
            if (src.Visibility() != wux::Visibility::Visible) continue;
            if (src.ActualWidth() < 1 || src.ActualHeight() < 1) continue;
            bool inside = false;
            for (auto& tg : targets) {
                if (el == tg || IsDescendantOf(el, tg)) {
                    inside = true;
                    break;
                }
            }
            if (!inside) continue;

            auto p = src.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            wuxc::TextBlock c;
            c.Text(src.Text());
            c.FontFamily(src.FontFamily());
            c.FontSize(src.FontSize());
            c.FontWeight(src.FontWeight());
            c.FontStyle(src.FontStyle());
            c.Foreground(src.Foreground());
            c.Opacity(src.Opacity() * spec.opacity / 100.0);
            c.IsHitTestVisible(false);
            wuxc::Canvas::SetLeft(c, p.X + dx - m.gridX);
            wuxc::Canvas::SetTop(c, p.Y + dy - m.gridY);
            g_mirrorCanvas.Children().Append(c);
            made.push_back(c);
        }
        if (made.empty()) return false;
        mine->tbs = made;

        for (auto& el : targets) {
            bool known = false;
            for (auto& h : g_mirrorHidden) {
                if (h.el == el) {
                    known = true;
                    break;
                }
            }
            if (!known) g_mirrorHidden.push_back(HiddenOriginal{el, el.Opacity()});
            el.Opacity(0);
        }

        static int mirrorLogs = 0;
        if (mirrorLogs++ < 12) {
            DiagLog(L"Mirrored %d text(s) for [%s]: group %dx%d at (%d,%d), drawn at center (%d,%d).",
                   (int)made.size(), spec.match.c_str(), (int)gw, (int)gh, (int)l, (int)t, (int)cx, (int)cy);
        }
        return true;
    } catch (...) {
        return false;
    }
}

wux::FrameworkElement ParentFE(const wux::DependencyObject& n) {
    try {
        return wuxm::VisualTreeHelper::GetParent(n).try_as<wux::FrameworkElement>();
    } catch (...) {
        return nullptr;
    }
}

bool IsDescendantOf(const wux::FrameworkElement& el, const wux::FrameworkElement& anc) {
    wux::DependencyObject n = el;
    for (int i = 0; i < 40 && n; i++) {
        if (n == anc) return true;
        n = wuxm::VisualTreeHelper::GetParent(n);
    }
    return false;
}

bool IsIconLike(const wux::FrameworkElement& el) {
    if (el.try_as<wuxc::FontIcon>() || el.try_as<wuxc::SymbolIcon>() || el.try_as<wuxc::Image>() ||
        el.try_as<wuxsh::Path>()) {
        return true;
    }
    if (auto tb = el.try_as<wuxc::TextBlock>()) {
        std::wstring t = tb.Text().c_str();
        return !t.empty() && t[0] >= 0xE000 && t[0] <= 0xF8FF;
    }
    return false;
}

bool InRegion(const wux::FrameworkElement& el, const wux::UIElement& content, const Metrics& m,
              double x0, double y0, double x1, double y1, double maxW, double maxH) {
    try {
        double w = el.ActualWidth();
        double h = el.ActualHeight();
        if (w < 1 || h < 1 || w > maxW * m.winW || h > maxH * m.winH) return false;
        auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
        double cx = (o.X + w / 2) / m.winW;
        double cy = (o.Y + h / 2) / m.winH;
        return cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1;
    } catch (...) {
        return false;
    }
}

double LeftOf(const wux::FrameworkElement& el, const wux::UIElement& content) {
    try {
        return el.TransformToVisual(content).TransformPoint(wf::Point{0, 0}).X;
    } catch (...) {
        return 0;
    }
}

void FindStatusTargets(const ScanResult& scan, const wux::UIElement& content, const Metrics& m,
                       const std::wstring& kind, std::vector<wux::FrameworkElement>& out) {
    if (m.winW < 1 || m.winH < 1) return;

    if (g_status.root != g_lockRootGrid) g_status = StatusCache();

    bool anyNamed = false;
    if (!g_status.byName) {
        wux::FrameworkElement namedNet{nullptr}, namedBat{nullptr};
        for (auto& el : scan.all) {
            if (el.Visibility() != wux::Visibility::Visible) continue;
            if (el.ActualWidth() < 1 || el.ActualHeight() < 1) continue;
            std::wstring n = el.Name().c_str();
            if (n == L"NetworkIconV2") {
                namedNet = el;
            } else if (n == L"NetworkIcon" && !namedNet) {
                namedNet = el;
            } else if (n == L"NewBatteryIcon" && !namedBat) {
                namedBat = el;
            }
        }
        anyNamed = namedNet || namedBat;
        if (namedNet && namedBat) {
            g_status.net = namedNet;
            g_status.bat = namedBat;
            g_status.pct = nullptr;
            g_status.byName = true;
            g_status.root = g_lockRootGrid;
            DiagLog(L"Status area: Wi-Fi [%s %dx%d] and battery [%s %dx%d] found by name.",
                   namedNet.Name().c_str(), (int)namedNet.ActualWidth(), (int)namedNet.ActualHeight(),
                   namedBat.Name().c_str(), (int)namedBat.ActualWidth(), (int)namedBat.ActualHeight());
        }
    }

    if (!g_status.byName && !anyNamed && !g_status.net && !g_status.bat && !g_status.pct) {
        wux::FrameworkElement pct{nullptr};
        std::vector<wux::FrameworkElement> icons;
        for (auto& el : scan.all) {
            if (el.Visibility() != wux::Visibility::Visible) continue;
            if (!InRegion(el, content, m, 0.70, 0.84, 1.0, 1.0, 0.12, 0.10)) continue;
            if (auto tb = el.try_as<wuxc::TextBlock>()) {
                std::wstring t = Trim(tb.Text().c_str());
                if (t.size() >= 2 && t.size() <= 5 && t.back() == L'%' && iswdigit(t[0])) {
                    if (!pct) pct = el;
                    continue;
                }
            }
            if (IsIconLike(el)) icons.push_back(el);
        }

        std::vector<wux::FrameworkElement> top;
        for (auto& c : icons) {
            bool nested = false;
            for (auto& o : icons) {
                if (o != c && IsDescendantOf(c, o)) {
                    nested = true;
                    break;
                }
            }
            if (!nested) top.push_back(c);
        }
        std::sort(top.begin(), top.end(), [&](const auto& a, const auto& b) {
            return LeftOf(a, content) < LeftOf(b, content);
        });

        static int logged = 0;
        if (logged++ < 3) {
            DiagLog(L"Status area: %d icon(s)%s found in the bottom-right corner.", (int)top.size(),
                   pct ? L" and a % text" : L"");
        }

        if (!top.empty()) {
            if (pct || top.size() >= 2) g_status.bat = top.back();
            if (top.size() >= 2) g_status.net = top[top.size() - 2];
            else if (!pct) g_status.net = top.front();
        }
        g_status.pct = pct;
        if (g_status.net || g_status.bat || g_status.pct) g_status.root = g_lockRootGrid;
    }

    if (kind == L"@network" || kind == L"@status") {
        if (g_status.net) out.push_back(g_status.net);
    }
    if (kind == L"@battery" || kind == L"@status") {
        if (g_status.bat) out.push_back(g_status.bat);
        if (g_status.pct) out.push_back(g_status.pct);
    }
}

void FindMediaTargets(const ScanResult& scan, const wux::UIElement& content, const Metrics& m,
                      std::vector<wux::FrameworkElement>& out) {
    wux::FrameworkElement best{nullptr};
    double bestArea = 0;
    for (auto& el : scan.all) {
        std::wstring n = el.Name().c_str();
        if (!(ContainsNoCase(n, L"media") || ContainsNoCase(n, L"gsmtc"))) continue;
        double area = el.ActualWidth() * el.ActualHeight();
        if (area > bestArea) {
            bestArea = area;
            best = el;
        }
    }
    if (best) {
        out.push_back(best);
        return;
    }

    if (m.winW < 1 || m.winH < 1) return;
    for (auto& el : scan.all) {
        if (!el.try_as<wuxp::ButtonBase>()) continue;
        if (!InRegion(el, content, m, 0.25, 0.91, 0.75, 1.0, 0.10, 0.10)) continue;
        wux::FrameworkElement node = el;
        for (int i = 0; i < 8; i++) {
            auto p = ParentFE(node);
            if (!p || p.ActualWidth() > 0.30 * m.winW || p.ActualHeight() > 0.085 * m.winH) break;
            node = p;
        }
        double area = node.ActualWidth() * node.ActualHeight();
        if (area > bestArea) {
            bestArea = area;
            best = node;
        }
    }
    if (best) out.push_back(best);
}

bool HasPinWord(const std::wstring& t) {
    size_t pos = 0;
    while ((pos = t.find(L"PIN", pos)) != std::wstring::npos) {
        bool before = pos > 0 && iswalpha(t[pos - 1]);
        bool after = pos + 3 < t.size() && iswalpha(t[pos + 3]);
        if (!before && !after) return true;
        pos += 3;
    }
    return false;
}

void FindPinTargets(const ScanResult& scan, const wux::UIElement& content, const Metrics& m,
                    std::vector<wux::FrameworkElement>& out) {
    std::vector<wux::FrameworkElement> labels;
    for (auto& el : scan.all) {
        std::wstring n = el.Name().c_str();
        if (ContainsNoCase(n, L"SecureGesture") || ContainsNoCase(n, L"SpeedBump")) {
            out.push_back(el);
        } else if (ContainsNoCase(n, L"BioFeedback")) {
            out.push_back(el);
            labels.push_back(el);
        } else if (auto tb = el.try_as<wuxc::TextBlock>()) {
            if (!tb.Text().empty() && HasPinWord(tb.Text().c_str())) {
                out.push_back(el);
                labels.push_back(el);
            }
        }
    }

    if (m.winW < 1 || m.winH < 1) return;
    for (auto& lab : labels) {
        try {
            if (lab.Visibility() != wux::Visibility::Visible) continue;
            double lw = lab.ActualWidth(), lh = lab.ActualHeight();
            if (lw < 1 || lh < 1) continue;
            auto lo = lab.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            double lcx = lo.X + lw / 2;
            for (auto& el : scan.all) {
                if (el == lab || !IsIconLike(el)) continue;
                std::wstring n = el.Name().c_str();
                if (ContainsNoCase(n, L"background") || ContainsNoCase(n, L"battery") ||
                    ContainsNoCase(n, L"network")) {
                    continue;
                }
                if (el.Visibility() != wux::Visibility::Visible) continue;
                double w = el.ActualWidth(), h = el.ActualHeight();
                if (w < 1 || h < 1 || w > 0.12 * m.winW || h > 0.20 * m.winH) continue;
                auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
                double cx = o.X + w / 2, bottom = o.Y + h;
                if (std::abs(cx - lcx) > std::max(lw, 0.08 * m.winW)) continue;
                if (bottom > lo.Y + 0.02 * m.winH || bottom < lo.Y - 0.25 * m.winH) continue;
                out.push_back(el);
            }
        } catch (...) {
        }
    }
}

void LogPinText(const ScanResult& scan, const wux::UIElement& content, const Metrics& m) {
    int& logged = g_pinLogged;
    std::wstring& last = g_pinLast;
    if (logged >= 8 || m.winW < 1 || m.winH < 1) return;
    for (auto& el : scan.all) {
        auto tb = el.try_as<wuxc::TextBlock>();
        if (!tb || tb.Text().empty()) continue;
        std::wstring text = tb.Text().c_str();
        if (!HasPinWord(text) || text == last) continue;
        last = text;
        logged++;
        try {
            auto o = tb.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            DiagLog(L"PIN text in this process: name=\"%s\" text=\"%s\" left=%d top=%d w=%d h=%d visible=%d",
                   tb.Name().c_str(), text.c_str(), (int)(o.X * 1000 / m.winW), (int)(o.Y * 1000 / m.winH),
                   (int)(tb.ActualWidth() * 1000 / m.winW), (int)(tb.ActualHeight() * 1000 / m.winH),
                   tb.Visibility() == wux::Visibility::Visible ? 1 : 0);
        } catch (...) {
        }
        break;
    }
}

void LogTopCenter(const ScanResult& scan, const wux::UIElement& content, const Metrics& m) {
    if (g_topLogCount >= 12 || m.winW < 1 || m.winH < 1) return;
    std::wstring sig;
    std::vector<std::wstring> rows;
    for (auto& el : scan.all) {
        try {
            if (el.Visibility() != wux::Visibility::Visible || el.Opacity() <= 0.01) continue;
            double w = el.ActualWidth(), h = el.ActualHeight();
            if (w < 1 || h < 1 || w > m.winW * 0.5 || h > m.winH * 0.2) continue;
            auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            int l = (int)(o.X * 1000 / m.winW), t = (int)(o.Y * 1000 / m.winH);
            int cx = l + (int)(w * 500 / m.winW);
            if (t > 300 || cx < 250 || cx > 750) continue;
            std::wstring cls = winrt::get_class_name(el).c_str();
            std::wstring text;
            if (auto tb = el.try_as<wuxc::TextBlock>()) text = tb.Text().c_str();
            bool glyph = cls.find(L"Icon") != std::wstring::npos || cls.find(L"Path") != std::wstring::npos ||
                         cls.find(L"Image") != std::wstring::npos || cls.find(L"Glyph") != std::wstring::npos;
            if (text.empty() && !glyph) continue;
            std::wstring chain;
            wux::DependencyObject p = wuxm::VisualTreeHelper::GetParent(el);
            for (int i = 0; p && i < 5; i++) {
                if (auto fe = p.try_as<wux::FrameworkElement>()) {
                    chain += (fe.Name().empty() ? winrt::get_class_name(fe) : fe.Name()).c_str();
                    chain += L" < ";
                }
                p = wuxm::VisualTreeHelper::GetParent(p);
            }
            wchar_t buf[900];
            _snwprintf_s(buf, _TRUNCATE, L"TOP: %s name=\"%s\" text=\"%.40s\" left=%d top=%d w=%d h=%d parents=%s", cls.c_str(),
                       el.Name().c_str(), text.c_str(), l, t, (int)(w * 1000 / m.winW), (int)(h * 1000 / m.winH),
                       chain.c_str());
            rows.push_back(buf);
            sig += buf;
        } catch (...) {
        }
    }
    if (rows.empty() || sig == g_topLast) return;
    g_topLast = sig;
    g_topLogCount++;
    for (size_t i = 0; i < rows.size() && i < 12; i++) DiagLog(L"%s", rows[i].c_str());
}

std::vector<wux::FrameworkElement> FindTargets(const std::wstring& match, const ScanResult& scan,
                                               const wux::UIElement& content, const Metrics& m) {
    std::vector<wux::FrameworkElement> targets;
    if (match == L"@clock" || match == L"@date") {
        bool seenClock = false;
        for (auto& el : scan.all) {
            auto tb = el.try_as<wuxc::TextBlock>();
            if (!tb || tb.Text().empty()) continue;
            if (tb.Visibility() != wux::Visibility::Visible && !IsApplied(tb)) continue;
            double size = tb.FontSize();
            if (!seenClock && size >= 40) {
                seenClock = true;
                if (match == L"@clock") {
                    targets.push_back(tb);
                    break;
                }
            } else if (seenClock && size >= 16 && size < 40) {
                targets.push_back(tb);
                break;
            }
        }
    } else if (match == L"@battery" || match == L"@network" || match == L"@status") {
        FindStatusTargets(scan, content, m, match, targets);
    } else if (match == L"@pin") {
        FindPinTargets(scan, content, m, targets);
    } else if (match == L"@media") {
        FindMediaTargets(scan, content, m, targets);
    } else {
        for (auto& el : scan.all) {
            if (_wcsicmp(el.Name().c_str(), match.c_str()) == 0) {
                targets.push_back(el);
            } else if (auto tb = el.try_as<wuxc::TextBlock>()) {
                if (ContainsNoCase(tb.Text().c_str(), match)) {
                    targets.push_back(ClimbToButton(tb));
                }
            }
        }
    }
    return targets;
}

void ApplyElementSpecs(const ScanResult& scan, const wux::Window& window,
                       const wux::UIElement& content) {
    if (g_elemSpecs.empty()) return;
    Metrics m = GetMetrics(window);

    for (auto& spec : g_elemSpecs) {
        const auto targets = FindTargets(spec.match, scan, content, m);
        try {
            bool statusKind = spec.match == L"@battery" || spec.match == L"@network" ||
                              spec.match == L"@status";
            if (statusKind && g_status.byName && spec.move && !spec.hide &&
                MirrorTargets(scan, targets, spec, m, content)) {
                continue;
            }
            ApplyToTargets(targets, spec, m, content);
        } catch (...) {
        }
    }
}

namespace ed { bool WriteUtf8(const std::wstring& path, const std::wstring& text); }

// Tells the editor how big Windows' own parts are and where they were before this mod moved them.
void MeasureParts(const ScanResult& scan, const wux::UIElement& content, const Metrics& m) {
    static std::wstring path;
    static bool failed = false;
    static LockParts saved;
    static std::map<std::wstring, PartBox> last;
    if (failed || m.winW < 1 || m.winH < 1) return;
    if (path.empty()) {
        try {
            path = winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str();
            path += kPartsFile;
        } catch (winrt::hresult_error const& e) {
            failed = true;
            DiagLog(L"Cannot tell the editor where the parts are (0x%08X)", (uint32_t)e.code());
            return;
        }
        ReadLockParts(path, saved);
    }

    std::map<std::wstring, PartBox> seen;
    for (PCWSTR key : kMeasuredParts) {
        double l = 1e9, t = 1e9, r = -1e9, b = -1e9, font = 0;
        bool hidden = false;
        for (auto& el : FindTargets(key, scan, content, m)) {
            const double w = el.ActualWidth(), h = el.ActualHeight();
            if (w < 1 || h < 1) continue;
            const AppliedElement* ours = FindApplied(el);
            if (ours && ours->hard) hidden = true;
            const auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            const double x = o.X - (ours ? ours->dx : 0), y = o.Y - (ours ? ours->dy : 0);
            l = std::min(l, x);
            t = std::min(t, y);
            r = std::max(r, x + w);
            b = std::max(b, y + h);
            if (auto tb = el.try_as<wuxc::TextBlock>()) font = tb.FontSize();
        }
        if (hidden || r < l || b < t) continue;
        if (l < -1 || t < -1 || r > m.winW + 1 || b > m.winH + 1) {
            if (key == kMeasuredParts[0]) return;  // the clock is outside: the lock screen is sliding away
            continue;
        }
        if (r - l > m.winW / 2 || b - t > m.winH / 4) continue;  // a container, not the part itself
        seen[key] = {(int)std::lround((l + r) / 2), (int)std::lround((t + b) / 2), (int)std::lround(r - l),
                     (int)std::lround(b - t), (int)std::lround(font)};
    }

    const int screenW = (int)std::lround(m.winW), screenH = (int)std::lround(m.winH);
    bool changed = false;
    if (saved.screenW != screenW || saved.screenH != screenH) {
        saved = {screenW, screenH, {}};
        last.clear();
    }
    for (auto& [key, box] : seen) {
        const auto before = last.find(key);
        if (before == last.end() || before->second != box) continue;  // wait until it stands still
        if (std::exchange(saved.boxes[key], box) != box) changed = true;
    }
    last = std::move(seen);
    if (!changed) return;
    std::wstring text = L"screen=" + std::to_wstring(screenW) + L"," + std::to_wstring(screenH) + L"\n";
    for (auto& [key, box] : saved.boxes) {
        text += key + L"=" + std::to_wstring(box[0]) + L"," + std::to_wstring(box[1]) + L"," +
                std::to_wstring(box[2]) + L"," + std::to_wstring(box[3]) + L"," + std::to_wstring(box[4]) + L"\n";
    }
    if (!ed::WriteUtf8(path, text)) DiagLog(L"Cannot write %s (error %u)", path.c_str(), GetLastError());
}

void RemoveKitClock();

void RevertElements() {
    RemoveKitClock();
    for (auto& c : g_clips) {
        try {
            c.first.Clip(c.second);
        } catch (...) {
        }
    }
    g_clips.clear();
    g_status = StatusCache();
    for (auto& h : g_mirrorHidden) {
        try {
            h.el.Opacity(h.opacity);
        } catch (...) {
        }
    }
    g_mirrorHidden.clear();
    if (g_mirrorCanvas) {
        try {
            if (g_lockRootGrid) {
                uint32_t idx = 0;
                if (g_lockRootGrid.Children().IndexOf(g_mirrorCanvas, idx)) {
                    g_lockRootGrid.Children().RemoveAt(idx);
                }
            }
        } catch (...) {
        }
        g_mirrorCanvas = nullptr;
    }
    g_mirrorCopies.clear();
    for (auto& a : g_applied) {
        try {
            a.el.Visibility(a.vis);
            a.el.RenderTransform(a.tr);
            if (a.faded) a.el.Opacity(a.opacity);
            if (a.hard) {
                a.el.Opacity(a.opacity);
                a.el.IsHitTestVisible(a.hitTest);
                a.el.Clip(a.clip);
                if (a.fg) {
                    if (auto tb = a.el.try_as<wuxc::TextBlock>()) tb.Foreground(a.fg);
                }
            }
        } catch (...) {
        }
    }
    g_applied.clear();
}

void LogElements(const ScanResult& scan, const wux::UIElement& content, double winW, double winH) {
    if (winW < 1 || winH < 1) return;
    int budget = 150;
    DiagLog(L"Lock screen elements you can use as match= (per-mille of the window):");
    for (auto& el : scan.all) {
        if (budget <= 0) break;
        try {
            std::wstring name = el.Name().c_str();
            std::wstring text;
            if (auto tb = el.try_as<wuxc::TextBlock>()) text = tb.Text().c_str();
            if (name.empty() && text.empty()) continue;
            auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            budget--;
            DiagLog(L"  %s name=\"%s\" text=\"%s\" left=%d top=%d w=%d h=%d",
                   winrt::get_class_name(el).c_str(), name.c_str(), text.c_str(),
                   (int)(o.X / winW * 1000), (int)(o.Y / winH * 1000),
                   (int)(el.ActualWidth() / winW * 1000), (int)(el.ActualHeight() / winH * 1000));
        } catch (...) {
        }
    }
}

void LogCorners(const ScanResult& scan, const wux::UIElement& content, const Metrics& m) {
    if (m.winW < 1 || m.winH < 1) return;
    int budget = 160;
    DiagLog(L"Elements in the bottom corner / bottom center (per-mille of the window):");
    for (auto& el : scan.all) {
        if (budget <= 0) break;
        if (!InRegion(el, content, m, 0.0, 0.70, 1.0, 1.0, 1.0, 0.35)) continue;
        try {
            std::wstring text;
            if (auto tb = el.try_as<wuxc::TextBlock>()) text = tb.Text().c_str();
            auto o = el.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
            budget--;
            DiagLog(L"  %s name=\"%s\" text=\"%s\" left=%d top=%d w=%d h=%d",
                   winrt::get_class_name(el).c_str(), el.Name().c_str(), text.c_str(),
                   (int)(o.X / m.winW * 1000), (int)(o.Y / m.winH * 1000),
                   (int)(el.ActualWidth() / m.winW * 1000), (int)(el.ActualHeight() / m.winH * 1000));
        } catch (...) {
        }
    }
}

void LogTree(const wux::DependencyObject& node, int depth, int& budget) {
    if (!node || depth > 16 || budget <= 0) return;
    budget--;

    std::wstring name;
    if (auto fe = node.try_as<wux::FrameworkElement>()) {
        name = fe.Name().c_str();
    }
    std::wstring indent(depth * 2, L' ');
    DiagLog(L"%s%s [%s]", indent.c_str(), winrt::get_class_name(node).c_str(), name.c_str());

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < childCount; i++) {
        try {
            LogTree(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1, budget);
        } catch (...) {
        }
    }
}

void LogClockElements(const wux::DependencyObject& node, const wux::UIElement& root,
                      double winW, double winH, int depth, int& budget) {
    if (!node || depth > 60 || budget <= 0 || winW < 1 || winH < 1) return;
    if (IsOurWidget(node)) return;

    if (auto tb = node.try_as<wuxc::TextBlock>()) {
        try {
            if (tb.Visibility() == wux::Visibility::Visible && tb.ActualWidth() > 0 &&
                tb.FontSize() >= 16) {
                auto origin = tb.TransformToVisual(root).TransformPoint(wf::Point{0, 0});
                budget--;
                DiagLog(L"  [%s] \"%s\" font=%d left=%d top=%d w=%d h=%d", tb.Name().c_str(),
                       tb.Text().c_str(), (int)tb.FontSize(), (int)(origin.X / winW * 1000),
                       (int)(origin.Y / winH * 1000), (int)(tb.ActualWidth() / winW * 1000),
                       (int)(tb.ActualHeight() / winH * 1000));
            }
        } catch (...) {
        }
    }

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < childCount; i++) {
        try {
            LogClockElements(wuxm::VisualTreeHelper::GetChild(node, i), root, winW, winH,
                             depth + 1, budget);
        } catch (...) {
        }
    }
}

void SetWidgetsHidden(bool hidden) {
    for (auto& el : g_hiddenWidgetElements) {
        try {
            el.Visibility(hidden ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        } catch (...) {
        }
    }
}

void AttachAndRefreshImpl() {
    ULONGLONG now = GetTickCount64();

    bool attached = (bool)g_lockRootGrid;
    ULONGLONG minGap = attached ? 1500 : 500;
    for (auto& es : g_elemSpecs) {
        if (es.match == L"@pin") {
            minGap = 400;
            break;
        }
    }
    if (ClockKitActive()) minGap = std::min<ULONGLONG>(minGap, 900);
    if (g_lastScanTick != 0 && now - g_lastScanTick < minGap) return;
    g_lastScanTick = now;

    wux::Window currentWindow{nullptr};
    try {
        currentWindow = wux::Window::Current();
        if (!currentWindow || !currentWindow.Visible()) {
            g_elemLogAttempts = 0;
            g_pinLogged = 0;
            g_pinLast.clear();
            g_topLogCount = 0;
            g_topLast.clear();
            return;
        }
    } catch (...) {
        return;
    }

    wux::UIElement content{nullptr};
    try {
        content = currentWindow.Content();
    } catch (...) {
        return;
    }
    if (!content) return;

    ScanResult scan;
    ScanNode(content, scan, 0);

    if (!scan.root && scan.firstGrid) {
        static bool loggedFallback = false;
        if (!loggedFallback) {
            loggedFallback = true;
            DiagLog(L"LockRootGrid not found; falling back to the first Grid in the tree.");
        }
        scan.root = scan.firstGrid;
    }

    if (!scan.root) {
        static ULONGLONG lastDump = 0;
        if (now - lastDump > 15000) {
            lastDump = now;
            int budget = 150;
            DiagLog(L"No usable root grid found. Visual tree dump follows:");
            LogTree(content, 0, budget);
        }
        return;
    }

    bool sameRoot = (g_lockRootGrid == scan.root);
    if (!sameRoot) {
        RemoveAllWidgets();
        g_applied.clear();
        g_lockRootGrid = scan.root;
        g_cfgLoaded = false;
        g_clockLogged = false;
        g_clockLogAttempts = 0;
        DiagLog(L"Attached to the lock screen visual tree.");
    }

    g_hiddenWidgetElements = scan.widgetElements;
    SetWidgetsHidden(g_settings.hideDefaultWidgets);

    static FILETIME s_clockFile{};
    FILETIME clockFile{};
    GetFileWriteTime(ContentDir() + L"clock-settings.txt", clockFile);
    if (FileTimeChanged(clockFile, s_clockFile)) {
        s_clockFile = clockFile;
        clockkit::LoadSettings();
        RemoveKitClock();
        g_cfgLoaded = false;
    }

    if (RefreshConfig()) {
        RemoveAllWidgets();
        RevertElements();
    }

    for (auto& rt : g_runtime) {
        if (!rt.container) {
            RemoveAllWidgets();
            break;
        }
    }

    if (g_runtime.empty() && !g_specs.empty()) {
        Metrics metrics = GetMetrics(currentWindow);
        for (auto& spec : g_specs) {
            WidgetRuntime rt;
            try {
                BuildWidget(spec, rt, metrics);
                if (rt.container) {
                    int at = spec.behind ? FindClockChildIndex() : -1;
                    if (spec.behind && at < 0) {
                        DiagLog(L"Clock not found; drawing the widget on top instead.");
                    }
                    if (at >= 0) {
                        g_lockRootGrid.Children().InsertAt((uint32_t)at, rt.container);
                    } else {
                        g_lockRootGrid.Children().Append(rt.container);
                    }
                }
            } catch (winrt::hresult_error const& e) {
                DiagLog(L"Failed to inject widget: %s", e.message().c_str());
                rt = WidgetRuntime();
            }
            g_runtime.push_back(rt);
        }
        DiagLog(L"Injected %d widget(s).", (int)g_runtime.size());
        g_lastRefreshTick = 0;
    }

    if (!g_clockLogged && g_clockLogAttempts < 5) {
        g_clockLogAttempts++;
        try {
            auto bounds = currentWindow.Bounds();
            int budget = 25;
            DiagLog(L"Lock screen text elements (per-mille of window %dx%d):", (int)bounds.Width,
                   (int)bounds.Height);
            LogClockElements(content, content, bounds.Width, bounds.Height, 0, budget);
            if (budget < 25) g_clockLogged = true;
        } catch (...) {
        }
    }

    try {
        MeasureParts(scan, content, GetMetrics(currentWindow));
    } catch (...) {
    }
    try {
        ApplyElementSpecs(scan, currentWindow, content);
    } catch (...) {
    }
    TickKitClock();
    try {
        LogPinText(scan, content, GetMetrics(currentWindow));
    } catch (...) {
    }
    try {
        LogTopCenter(scan, content, GetMetrics(currentWindow));
    } catch (...) {
    }
    g_elemLogAttempts++;
    if (g_elemLogAttempts == 2 || g_elemLogAttempts == 10) {
        Metrics lm = GetMetrics(currentWindow);
        LogElements(scan, content, lm.winW, lm.winH);
        LogCorners(scan, content, lm);
        int treeBudget = 300;
        DiagLog(L"Visual tree (class [name]):");
        LogTree(content, 0, treeBudget);
    }

    bool due = (g_lastRefreshTick == 0) ||
               (now - g_lastRefreshTick) >= (ULONGLONG)g_settings.refreshSeconds * 1000;
    if (due) g_lastRefreshTick = now;

    size_t count = std::min(g_specs.size(), g_runtime.size());
    for (size_t i = 0; i < count; i++) {
        const WidgetSpec& spec = g_specs[i];
        WidgetRuntime& rt = g_runtime[i];
        if (!rt.container) continue;

        std::wstring path = spec.file.empty() ? L"" : ResolvePath(spec.file);

        if (!rt.loaded) {
            FILETIME wt{};
            if (!path.empty() && GetFileWriteTime(path, wt)) rt.lastWrite = wt;
            ReloadWidget(spec, rt);
            rt.loaded = true;
            continue;
        }

        if (path.empty() && spec.text.find(L'{') != std::wstring::npos) {
            std::wstring now_ = ExpandClock(spec.text);
            if (rt.art) {
                if (rt.artShown != now_ || now_.rfind(L"{retro}", 0) == 0 || now_.rfind(L"{spotify}", 0) == 0 || now_.rfind(L"{xaml}", 0) == 0) {
                    rt.artShown = now_;
                    BuildArtClock(rt.art, now_, rt.fontPx, spec, rt.artState);
                }
            } else if (rt.text.Text() != now_) {
                rt.text.Text(now_);
            }
        }

        if (!due || path.empty()) continue;

        FILETIME wt{};
        bool haveWt = GetFileWriteTime(path, wt);
        bool changed = (haveWt && FileTimeChanged(wt, rt.lastWrite)) ||
                       spec.type == ContentType::Text;
        if (changed) {
            ReloadWidget(spec, rt);
            if (haveWt) rt.lastWrite = wt;
        }
    }
}

void AttachAndRefresh() {
    try {
        AttachAndRefreshImpl();
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"AttachAndRefresh error: %s", e.message().c_str());
    } catch (...) {
        DiagLog(L"AttachAndRefresh: unknown error.");
    }
}

void RebuildEverything() {
    LoadSettings();
    RemoveAllWidgets();
    RevertElements();
    SetWidgetsHidden(false);
    g_lockRootGrid = nullptr;
    g_cfgLoaded = false;
    g_lastScanTick = 0;
    g_lastRefreshTick = 0;
    AttachAndRefresh();
}


UINT g_runOnUiThreadMessage = 0;

using RunOnUiThreadProc = void(WINAPI*)(PVOID);

struct RunOnUiThreadData {
    RunOnUiThreadProc proc;
    PVOID param;
    bool ran;
};

LRESULT CALLBACK RunOnUiThreadHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto* msg = reinterpret_cast<CWPSTRUCT*>(lParam);
        if (msg->message == g_runOnUiThreadMessage) {
            auto* data = reinterpret_cast<RunOnUiThreadData*>(msg->lParam);
            if (data && data->proc && !data->ran) {
                data->ran = true;
                data->proc(data->param);
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool RunOnUiThread(HWND hWnd, RunOnUiThreadProc proc, PVOID param) {
    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) return false;

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnUiThreadHookProc, nullptr, threadId);
    if (!hook) return false;

    RunOnUiThreadData data{proc, param, false};
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hWnd, g_runOnUiThreadMessage, 0, reinterpret_cast<LPARAM>(&data),
                        SMTO_ABORTIFHUNG, 3000, &result);

    UnhookWindowsHookEx(hook);
    return data.ran;
}

LRESULT CALLBACK GetMessageHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        AttachAndRefresh();
        if (g_settingsDirty.exchange(false)) {
            RebuildEverything();
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

BOOL CALLBACK FindCoreWindowProc(HWND hWnd, LPARAM lParam) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (processId != GetCurrentProcessId()) return TRUE;

    WCHAR className[128];
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 &&
        _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindCoreWindow() {
    HWND found = nullptr;
    EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
        if (g_getMessageHook.load()) break;

        HWND window = FindCoreWindow();
        if (!window || !IsWindowVisible(window)) continue;

        DWORD threadId = GetWindowThreadProcessId(window, nullptr);
        HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageHookProc, nullptr, threadId);
        if (hook) {
            g_coreWindow = window;
            g_getMessageHook = hook;
            DiagLog(L"Installed WH_GETMESSAGE hook on UI thread %u.", threadId);
            break;
        }
    }

    while (WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT) {
        HWND window = g_coreWindow.load();
        if (!window) continue;
        if (!IsWindow(window)) {
            DiagLog(L"Lock screen window gone; stopping worker.");
            break;
        }
        PostMessageW(window, WM_NULL, 0, 0);
    }

    return 0;
}


namespace ed {
using namespace Gdiplus;

enum Kind { kImage, kVideo, kText, kTextFile, kElement };

struct Item {
    Kind kind = kText;
    std::wstring file, text, preview, match, color = L"#FFFFFFFF", font;
    double x = 0.5, y = 0.5, w = 0.25, h = 0.25, size = 0.035, rot = 0;
    bool mute = true, stretch = false, behind = false, hide = false, moved = false, colorSet = false;
    int glass = -1;
    LookValues look = kNoOwnLook;
    int opacity = 100;
    std::shared_ptr<Bitmap> img;
    std::wstring retro;
    bool sharp = false;
    int lines = 4;
    std::wstring autoColor;
    int hidden = 0;
    std::wstring player;
    std::wstring anim;
};

struct Choice { PCWSTR name; PCWSTR match; };
const Choice kChoices[] = {
    {L"Clock", L"@clock"},
    {L"Date", L"@date"},
    {L"\"Add widgets\" button", L"Add widgets"},
    {L"Media player (song + play/pause)", L"@media"},
    {L"Wi-Fi / network icon", L"@network"},
    {L"Battery (icon + %)", L"@battery"},
    {L"Wi-Fi + battery together", L"@status"},
    {L"\"Enter your PIN\" prompt", L"@pin"},
};

enum {
    IdScreen = 100, IdNumW, IdNumH, IdList, IdAddMedia, IdAddText, IdAddClock, IdEditText, IdColor,
    IdRemove, IdUp, IdDown, IdFill, IdAddElement, IdAddAll, IdStretch, IdFree, IdAuto, IdBehind,
    IdHide, IdSave, IdCenter, IdRevert, IdClose, IdChoices, IdCustom, IdClockSettings, IdThisClock,
    IdOpacity, IdOpacityAll, IdThisWidget, IdModern, IdReset, IdUndo, IdRedo, IdAddWidget, IdAddViz, IdImport, IdExport, IdLevel = 200, IdTune = 240
};
const UINT kTrayMsg = WM_APP + 1;
const UINT kQuitMsg = WM_APP + 2;
const UINT kSlideMsg = WM_APP + 3;

struct Row { HWND name, bar, val; };

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_stop = nullptr;
HWND g_tray, g_form, g_panel, g_cmb, g_numW, g_numH, g_list, g_hint, g_status;
bool g_free = false;
HWND g_chkFree;
HWND g_chkStretch, g_chkAuto, g_chkBehind, g_chkHide;
HWND g_lblSize, g_lblX, g_lblNote, g_title;
Row g_rW, g_rH, g_rT, g_rRot, g_rCT, g_rCS, g_rLen, g_rTall;
HFONT g_font;
HICON g_icon;
HICON g_bigIcon = nullptr;
UINT g_taskbarCreated;
double g_dpi = 1.0, g_screenDpi = 1.0;  // g_dpi shrinks to fit the editor; this one does not
std::vector<Item> g_items;
std::vector<RECT> g_screens;
std::vector<double> g_scales;  // Windows display scale of each of them
int g_sel = -1;
bool g_drag = false, g_loading = false, g_resizing = false;
double g_dx = 0, g_dy = 0;
constexpr double kPresetW = 1536, kPresetH = 864;  // DIP of the 1920 x 1080 screen at 125% the presets come from
double g_dipW = kPresetW, g_dipH = kPresetH;       // the chosen screen in DIP, the unit the lock screen is laid out in
double g_clockTop = 0.14, g_clockSize = 96 / kPresetH;  // of kPresetH

int S(double v) { return (int)std::lround(v * g_dpi); }
double Clampd(double v, double lo, double hi) { return v < lo ? lo : (v > hi ? hi : v); }
std::wstring Lower(std::wstring s) { for (auto& c : s) c = (wchar_t)towlower(c); return s; }
std::wstring CfgFile() { return ContentDir() + L"widgets.txt"; }
void GrantRead(const std::wstring& path) {
    if (GetFileAttributesW(path.c_str()) & FILE_ATTRIBUTE_DIRECTORY) return;
    std::wstring args = L"\"" + path + L"\" /grant *S-1-15-2-1:(RX)";
    ShellExecuteW(nullptr, L"open", L"icacls.exe", args.c_str(), nullptr, SW_HIDE);
}
void EnsureContentDir() {
    std::wstring dir = ContentDir();
    if (!dir.empty() && dir.back() == L'\\') dir.pop_back();
    if (SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr) != ERROR_SUCCESS) return;
    std::wstring args = L"\"" + dir + L"\" /grant *S-1-15-2-1:(OI)(CI)(RX)";
    ShellExecuteW(nullptr, L"open", L"icacls.exe", args.c_str(), nullptr, SW_HIDE);
}
void KeepInView();
std::wstring PreviewText(const std::wstring& s) {
    std::wstring t = ExpandClock(s);
    return IsArtClock(t) ? t.substr(t.find(L'}') + 1) : t;
}
Item* Sel() { return g_sel >= 0 && g_sel < (int)g_items.size() ? &g_items[g_sel] : nullptr; }
bool IsText(const Item& it) { return it.kind == kText || it.kind == kTextFile; }

std::wstring Num(double v) {
    long long n = std::llround(std::fabs(v) * 10000);
    std::wstring frac = std::to_wstring(n % 10000);
    frac.insert(0, 4 - frac.size(), L'0');
    return (v < 0 && n ? L"-" : L"") + std::to_wstring(n / 10000) + L"." + frac;
}

std::wstring WindowString(HWND h) {
    std::wstring s(GetWindowTextLengthW(h) + 1, L'\0');
    s.resize(GetWindowTextW(h, &s[0], (int)s.size()));
    return s;
}

bool WriteUtf8(const std::wstring& path, const std::wstring& text) {
    int n = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string out(n, '\0');
    if (n) WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), &out[0], n, nullptr, nullptr);
    std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = WriteFile(h, out.data(), (DWORD)out.size(), &written, nullptr) && written == out.size();
    CloseHandle(h);
    return ok && MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

std::wstring ClockFile() {
    WCHAR buf[MAX_PATH] = L"";
    GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH);
    return std::wstring(buf) + L"\\LockWidgetPickerClock.txt";
}

void LoadClock() {
    std::wstring err, text = ReadTextFileUtf8(ClockFile(), err);
    g_free = text.find(L"free=1") != std::wstring::npos;

}

void SaveClock() {
    WriteUtf8(ClockFile(), L"top=" + Num(g_clockTop) + L"\r\nsize=" + Num(g_clockSize) + L"\r\nfree=" + (g_free ? L"1" : L"0") + L"\r\n");
}


Kind KindFromFile(const std::wstring& file) {
    ContentType t = DetectContentType(L"auto", LowerExtension(file));
    return t == ContentType::Image ? kImage : t == ContentType::Video ? kVideo : kTextFile;
}

void LoadImageFor(Item& it) {
    std::vector<BYTE> bytes;
    std::wstring err;
    if (!ReadFileBytes(ResolvePath(it.file), bytes, 64ull * 1024 * 1024, err) || bytes.empty()) return;
    IStream* stream = SHCreateMemStream(bytes.data(), (UINT)bytes.size());
    if (!stream) return;
    Bitmap src(stream);
    if (src.GetLastStatus() == Ok && src.GetWidth()) {
        const double k = std::min(1.0, 1280.0 / std::max(src.GetWidth(), src.GetHeight()));
        const int w = std::max(1, (int)(src.GetWidth() * k)), h = std::max(1, (int)(src.GetHeight() * k));
        auto copy = std::make_shared<Bitmap>(w, h, PixelFormat32bppPARGB);
        Graphics g(copy.get());
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(&src, 0, 0, w, h);
        it.img = copy;
    }
    stream->Release();
}

void LoadVideoFrameFor(Item& it) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(SHCreateItemFromParsingName(ResolvePath(it.file).c_str(), nullptr, IID_PPV_ARGS(factory.put())))) return;
    HBITMAP hbm = nullptr;
    if (FAILED(factory->GetImage(SIZE{640, 640}, SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY, &hbm))) return;
    {
        Bitmap src(hbm, nullptr);
        if (src.GetLastStatus() == Ok && src.GetWidth()) {
            auto copy = std::make_shared<Bitmap>(src.GetWidth(), src.GetHeight(), PixelFormat32bppPARGB);
            Graphics g(copy.get());
            g.DrawImage(&src, 0, 0, src.GetWidth(), src.GetHeight());
            it.img = copy;
        }
    }
    DeleteObject(hbm);
}

Item NewItem(Kind kind, const std::wstring& file, const std::wstring& text) {
    Item it;
    it.kind = kind;
    it.file = file;
    it.text = text;
    if (IsText(it)) {
        it.w = 0.4;
        it.h = 0;
        it.preview = text;
        if (kind == kTextFile) {
            std::wstring err;
            it.preview = ReadTextFileUtf8(ResolvePath(file), err);
            if (!err.empty()) it.preview = L"(missing: " + file + L")";
        }
    } else if (kind == kImage) {
        LoadImageFor(it);
    } else if (kind == kVideo) {
        LoadVideoFrameFor(it);
    }
    return it;
}

LockParts g_parts;
FILETIME g_partsRead{};

void ElementPreset(Item& it) {
    std::wstring k = Lower(it.match);
    double p[4] = {0.5, 0.5, 0.12, 0.05};
    auto set = [&](double a, double b, double c, double d) { p[0] = a; p[1] = b; p[2] = c; p[3] = d; };
    if (k == L"add widgets") set(0.5, 0.865, 125 / kPresetW, 32 / kPresetH);
    else if (k == L"@media") set(0.5, 0.945, 298 / kPresetW, 63 / kPresetH);
    else if (k == L"@network") set(0.9185, 0.9665, 0.012, 0.030);
    else if (k == L"@battery") set(0.9600, 0.9670, 0.044, 0.026);
    else if (k == L"@status") set(0.9475, 0.9665, 0.070, 0.030);
    else if (k == L"@clock") set(0.5, g_clockTop + 0.62 * g_clockSize, 0.14, g_clockSize * 1.33);
    else if (k == L"@date") set(0.5, g_clockTop + 1.39 * g_clockSize, 0.14, g_clockSize * 0.28);
    else if (k == L"@pin") set(0.5, 0.083, 0.08, 0.075);

    // These are shares of the preset screen. Windows sizes the parts in DIP and hangs them on an edge, so on
    // any other screen they keep their DIP size and distance, not their share.
    double fromW = kPresetW, fromH = kPresetH;
    if (const auto real = g_parts.boxes.find(k); real != g_parts.boxes.end()) {
        fromW = g_parts.screenW;
        fromH = g_parts.screenH;
        for (int i = 0; i < 4; i++) p[i] = real->second[i] / (i % 2 ? fromH : fromW);
    }
    auto place = [](double at, double from, double to) {
        const double dip = at * from;
        return (at < 0.45 ? dip : at > 0.55 ? to - (from - dip) : to / 2 + dip - from / 2) / to;
    };
    it.x = place(p[0], fromW, g_dipW);
    it.y = place(p[1], fromH, g_dipH);
    it.w = p[2] * fromW / g_dipW;
    it.h = p[3] * fromH / g_dipH;
}

Item NewElement(const std::wstring& match) {
    Item it;
    it.kind = kElement;
    it.match = match;
    ElementPreset(it);
    return it;
}

// Puts Windows' own parts where the chosen screen has them. Moved ones stay and only get their size.
void RefreshParts() {
    for (auto& it : g_items) {
        if (it.kind != kElement) continue;
        const Item real = NewElement(it.match);
        it.w = real.w;
        it.h = real.h;
        if (!it.moved) it.x = real.x, it.y = real.y;
    }
}

using Entry = std::vector<std::pair<std::wstring, std::wstring>>;

void AddEntry(const Entry& e) {
    auto get = [&](PCWSTR key) -> const std::wstring* {
        const std::wstring* r = nullptr;
        for (auto& kv : e) if (kv.first == key) r = &kv.second;
        return r;
    };
    auto num = [&](PCWSTR key, double& out) { if (auto v = get(key)) out = ParseSigned(*v); };
    auto flag = [&](PCWSTR key, bool& out) { if (auto v = get(key)) out = *v != L"0"; };

    if (auto m = get(L"match")) {
        Item it = NewElement(*m);
        flag(L"hide", it.hide);
        if (auto v = get(L"opacity")) it.opacity = std::clamp((int)ParseSigned(*v), 0, 100);
        if (get(L"x") || get(L"y")) it.moved = true;
        num(L"x", it.x);
        num(L"y", it.y);
        g_items.push_back(it);
        return;
    }
    Item it;
    auto file = get(L"file");
    if (file && !file->empty()) it = NewItem(KindFromFile(*file), *file, L"");
    else if (auto t = get(L"text")) it = NewItem(kText, L"", UnescapeText(*t));
    else return;
    num(L"x", it.x); num(L"y", it.y); num(L"w", it.w); num(L"h", it.h);
    num(L"size", it.size); num(L"rot", it.rot);
    if (auto c = get(L"color")) it.color = *c;
    flag(L"colorset", it.colorSet);
    if (auto v = get(L"glass")) it.glass = std::clamp((int)ParseSigned(*v), -1, 200);
    if (auto f = get(L"font")) it.font = *f;
    if (auto v = get(L"opacity")) it.opacity = std::clamp((int)ParseSigned(*v), 0, 100);
    for (int i = 0; i < kLookCount; i++) {
        if (auto v = get(kLookFields[i].key)) it.look[i] = std::clamp((int)ParseSigned(*v), -1, LookMax(i));
    }
    flag(L"mute", it.mute); flag(L"stretch", it.stretch); flag(L"back", it.behind);
    if (auto v = get(L"retro")) it.retro = *v;
    if (auto v = get(L"player")) it.player = *v;
    if (auto v = get(L"corners")) it.sharp = (*v == L"sharp");
    if (auto v = get(L"lines")) it.lines = (std::max)(1, (std::min)(7, _wtoi(v->c_str())));
    if (auto v = get(L"autocolor")) it.autoColor = *v;
    if (auto v = get(L"hidden")) it.hidden = _wtoi(v->c_str());
    if (auto v = get(L"anim")) it.anim = *v;
    g_items.push_back(it);
}

std::vector<std::wstring> Lines(const std::wstring& text) {
    std::vector<std::wstring> out;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        out.push_back(Trim(text.substr(start, end - start)));
        start = end + 1;
    }
    return out;
}

std::vector<Entry> ReadEntries(const std::wstring& text) {
    std::vector<Entry> out;
    for (auto& line : Lines(text)) {
        if (line.empty() || line[0] == L'#' || line[0] == L';') continue;
        if (!_wcsicmp(line.c_str(), L"[widget]") || !_wcsicmp(line.c_str(), L"[element]")) {
            out.push_back({});
            continue;
        }
        size_t eq = line.find(L'=');
        if (out.empty() || eq == std::wstring::npos || eq == 0) continue;
        out.back().push_back({Lower(Trim(line.substr(0, eq))), Trim(line.substr(eq + 1))});
    }
    return out;
}

void ImportConfig() {
    g_items.clear();
    if (PathFileExistsW(CfgFile().c_str())) {
        std::wstring err, text = ReadTextFileUtf8(CfgFile(), err);
        for (auto& e : ReadEntries(text)) AddEntry(e);
    } else {
        WIN32_FIND_DATAW fd;
        HANDLE find = FindFirstFileW((ContentDir() + L"*").c_str(), &fd);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                Kind k = KindFromFile(fd.cFileName);
                if (k == kTextFile) continue;
                Item it = NewItem(k, fd.cFileName, L"");
                it.y = 0.85;
                PositionOverride pos;
                if (ReadLegacyPosition(ContentDir() + L"widget-position.txt", pos) && pos.valid) {
                    it.x = pos.x;
                    it.y = pos.y;
                    if (pos.w > 0) it.w = pos.w;
                    if (pos.h > 0) it.h = pos.h;
                }
                g_items.push_back(it);
                break;
            } while (FindNextFileW(find, &fd));
            FindClose(find);
        }
    }
    g_sel = g_items.empty() ? -1 : 0;
}

void Status(const std::wstring& s) { SetWindowTextW(g_status, s.c_str()); }

// copies.txt lists the media the editor copied into the content folder itself.
// Only those are ever removed automatically; files you put there stay.
std::wstring CopiesFile() { return ContentDir() + L"copies.txt"; }

void RememberCopy(const std::wstring& name) {
    std::wstring err;
    const std::wstring text = ReadTextFileUtf8(CopiesFile(), err);
    WriteUtf8(CopiesFile(), text + name + L"\r\n");
}

// Call only when undo history is empty or about to be thrown away.
void CleanCopies() {
    std::wstring err;
    const std::wstring layout = ReadTextFileUtf8(CfgFile(), err);
    if (!err.empty()) return;  // no readable layout, so nothing is known to be unused

    std::vector<std::wstring> used;
    for (auto& e : ReadEntries(layout)) {
        for (auto& kv : e) if (kv.first == L"file") used.push_back(kv.second);
    }
    for (auto& it : g_items) used.push_back(it.file);

    // Widgets in the root folder can show a picture with Tag="file:name".
    std::wstring widgets;
    for (PCWSTR pattern : {L"*.wid", L"*.xaml"}) {
        WIN32_FIND_DATAW fd;
        HANDLE find = FindFirstFileW((ContentDir() + pattern).c_str(), &fd);
        if (find == INVALID_HANDLE_VALUE) continue;
        do {
            std::wstring e;
            widgets += ReadTextFileUtf8(ContentDir() + fd.cFileName, e);
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }

    std::wstring list = ReadTextFileUtf8(CopiesFile(), err), keep;
    if (!err.empty()) return;
    for (auto& name : Lines(list)) {
        if (name.empty() || name.find(L"..") != std::wstring::npos || name.find(L':') != std::wstring::npos) continue;
        const bool needed = std::any_of(used.begin(), used.end(), [&](const std::wstring& u) {
            return !_wcsicmp(u.c_str(), name.c_str());
        }) || widgets.find(L"file:" + name) != std::wstring::npos;
        const std::wstring path = ContentDir() + name;
        if (needed || (!DeleteFileW(path.c_str()) && PathFileExistsW(path.c_str()))) {
            keep += name + L"\r\n";  // still in use, or locked: try again next time
            continue;
        }
        const size_t slash = name.find(L'/');
        if (slash != std::wstring::npos) RemoveDirectoryW((ContentDir() + name.substr(0, slash)).c_str());
    }
    WriteUtf8(CopiesFile(), keep);
}

std::wstring SerializeItem(const Item& it) {
    std::wstring s;
    auto line = [&](const std::wstring& k, const std::wstring& v) { s += k + L"=" + v + L"\r\n"; };
    if (it.kind == kElement) {
        s += L"[element]\r\n";
        line(L"match", it.match);
        line(L"hide", it.hide ? L"1" : L"0");
        if (it.moved) { line(L"x", Num(it.x)); line(L"y", Num(it.y)); }
        if (it.opacity < 100) line(L"opacity", std::to_wstring(it.opacity));
    } else {
        s += L"[widget]\r\n";
        if (it.kind == kText) {
            std::wstring esc;
            for (wchar_t c : it.text) {
                if (c == L'\\') esc += L"\\\\";
                else if (c == L'\n') esc += L"\\n";
                else if (c != L'\r') esc += c;
            }
            line(L"text", esc);
        } else {
            line(L"file", it.file);
        }
        line(L"x", Num(it.x)); line(L"y", Num(it.y)); line(L"w", Num(it.w)); line(L"h", Num(it.h));
        if (it.rot != 0) line(L"rot", Num(it.rot));
        if (it.stretch && (it.kind == kImage || it.kind == kVideo)) line(L"stretch", L"1");
        if (it.behind) line(L"back", L"1");
        if (IsText(it)) { line(L"size", Num(it.size)); line(L"color", it.color); }
        if (it.colorSet) line(L"colorset", L"1");
        if (it.glass >= 0) line(L"glass", std::to_wstring(it.glass));
        if (it.opacity < 100) line(L"opacity", std::to_wstring(it.opacity));
        for (int i = 0; i < kLookCount; i++) {
            if (it.look[i] >= 0) line(kLookFields[i].key, std::to_wstring(it.look[i]));
        }
        if (!it.font.empty()) line(L"font", it.font);
        if (!it.retro.empty()) line(L"retro", it.retro);
        if (!it.player.empty()) line(L"player", it.player);
        if (it.sharp) line(L"corners", L"sharp");
        if (it.lines != 4) line(L"lines", std::to_wstring(it.lines));
        if (!it.autoColor.empty()) line(L"autocolor", it.autoColor);
        if (it.hidden) line(L"hidden", std::to_wstring(it.hidden));
        if (!it.anim.empty()) line(L"anim", it.anim);
        if (it.kind == kVideo) line(L"mute", it.mute ? L"1" : L"0");
    }
    return s;
}

void SaveConfig() {
    KeepInView();
    std::wstring s = L"# Lock screen widgets. Written by the Windhawk tray editor.\r\n"
                     L"# x/y = center, w/h = size, all as fractions of the screen. Later widgets draw on top.\r\n";
    for (auto& it : g_items) {
        s += L"\r\n" + SerializeItem(it);
    }
    EnsureContentDir();
    if (WriteUtf8(CfgFile(), s)) {
        GrantRead(CfgFile());
        for (auto& it : g_items) if (!it.file.empty()) GrantRead(ResolvePath(it.file));
        Status(L"Saved " + std::to_wstring(g_items.size()) + L" widget(s) to " + CfgFile() +
               L" - shows up next time the lock screen appears (Win+L).");
    } else {
        Status(L"Could not save (error " + std::to_wstring(GetLastError()) +
               L"). Give your user write access to the content folder.");
    }
}


struct Snapshot {
    std::vector<Item> items;
    int sel;
    double clockTop, clockSize;
    std::wstring key;
};
std::vector<Snapshot> g_history;
size_t g_histPos = 0;

void UpdateUndoButtons() {
    EnableWindow(GetDlgItem(g_form, IdUndo), g_histPos > 0);
    EnableWindow(GetDlgItem(g_form, IdRedo), g_histPos + 1 < g_history.size());
}

void Record() {
    if (GetCapture()) return;
    std::wstring key = Num(g_clockTop) + L" " + Num(g_clockSize);
    for (auto& it : g_items) key += L"\n" + SerializeItem(it) + (it.moved ? L"*" : L"");
    if (!g_history.empty()) {
        if (g_history[g_histPos].key == key) return;
        g_history.erase(g_history.begin() + g_histPos + 1, g_history.end());
    }
    g_history.push_back({g_items, g_sel, g_clockTop, g_clockSize, key});
    if (g_history.size() > 100) g_history.erase(g_history.begin());
    g_histPos = g_history.size() - 1;
    UpdateUndoButtons();
}

void AutoSave() {
    Record();
    if (SendMessageW(g_chkAuto, BM_GETCHECK, 0, 0) == BST_CHECKED) SaveConfig();
}
void Repaint() { InvalidateRect(g_panel, nullptr, FALSE); }

std::map<std::wstring, std::wstring> g_tags;

std::wstring Capital(std::wstring s) {
    if (!s.empty()) s[0] = (wchar_t)towupper(s[0]);
    return s;
}

std::wstring WidgetTag(const std::wstring& name) {
    auto found = g_tags.find(name);
    if (found != g_tags.end()) return found->second;
    std::wstring none, tag;
    const std::wstring text = ReadTextFileUtf8(ResolvePath(name), none);
    const size_t at = text.find(L"@tag");
    if (at != std::wstring::npos) {
        tag = text.substr(at + 4, text.find_first_of(L"\r\n", at) - at - 4);
        tag = Trim(tag.substr(0, tag.find(L"-->")));
    }
    return g_tags[name] = tag.empty() ? L"Widget" : Capital(tag);
}

std::wstring Label(const Item& it) {
    switch (it.kind) {
        case kImage: return L"[Image] " + it.file;
        case kVideo: return L"[Video] " + it.file;
        case kTextFile: return L"[Text file] " + it.file;
        case kElement: {
            std::wstring n = it.match;
            for (auto& c : kChoices) if (!_wcsicmp(c.match, it.match.c_str())) n = c.name;
            return L"[Part] " + Capital(n);
        }
        default: break;
    }
    auto is = [&](PCWSTR tag) { return it.text.rfind(tag, 0) == 0; };
    if (is(L"{xaml}")) {
        const std::wstring path = it.text.substr(6);
        std::wstring name = path.substr(path.find_last_of(L"\\/") + 1);
        name = name.substr(0, name.find_last_of(L'.'));
        return L"[" + WidgetTag(path) + L"] " + Capital(name);
    }
    if (is(L"{viz}")) return std::wstring(L"[Viz] ") + viz::kStyleNames[viz::Parse(it.retro).style];
    if (is(L"{retro}")) return L"[Widget] Retro player";
    if (is(L"{lyrics}")) {
        if (it.hidden & lyricsw::kLyricsBits) return L"[Widget] Player";
        if ((it.hidden & lyricsw::kPlayerBits) == lyricsw::kPlayerBits) return L"[Widget] Lyrics";
        return L"[Widget] Lyrics player";
    }
    if (is(L"{spotify}")) return L"[Widget] Spotify player";
    const std::pair<PCWSTR, PCWSTR> clocks[] = {
        {L"{stencil}", L"Glass Cutout"}, {L"{rails}", L"Glass Pinstripe"}, {L"{tall}", L"Glass Tower"},
        {L"{flip}", L"Flap Glass"}, {L"{flipdark}", L"Flap Classic"}, {L"{neon}", L"Neon HUD"},
        {L"{clearline}", L"Clearline"}, {L"{terminal}", L"Block Terminal"}};
    for (auto& [tag, name] : clocks) {
        if (is(tag)) return std::wstring(L"[Clock] ") + name;
    }
    if (it.text.find(L"{HH}") != std::wstring::npos || it.text.find(L"{h}") != std::wstring::npos) {
        return L"[Clock] Digital";
    }
    std::wstring t = it.text.substr(0, it.text.find_first_of(L"\r\n"));
    if (t.size() > 24) t = t.substr(0, 24) + L"...";
    return L"[Text] " + Capital(t);
}

Color HexColor(const std::wstring& hex) {
    std::wstring h = !hex.empty() && hex[0] == L'#' ? hex.substr(1) : hex;
    if (h.size() == 6) h = L"FF" + h;
    if (h.size() != 8) return Color(255, 255, 255, 255);
    return Color((ARGB)wcstoul(h.c_str(), nullptr, 16));
}


void RoundPath(GraphicsPath& p, RectF r, float rad) {
    rad = std::fmax(1.0f, std::fmin(rad, std::fmin(r.Width, r.Height) / 2));
    float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}

void Str(Graphics& g, const std::wstring& s, RectF r, float px, Color c, int style = FontStyleRegular,
         bool center = true, PCWSTR family = L"Segoe UI") {
    FontFamily fam(family);
    Font f(&fam, std::fmax(1.0f, px), style, UnitPixel);
    StringFormat sf;
    sf.SetFormatFlags(StringFormatFlagsNoWrap);
    if (center) {
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
    }
    SolidBrush br(c);
    g.DrawString(s.c_str(), -1, &f, r, &sf, &br);
}

void WifiIcon(Graphics& g, RectF r) {
    float s = std::fmin(r.Width, r.Height), cx = r.X + r.Width / 2, cy = r.Y + r.Height * 0.78f;
    Pen pen(Color::White, std::fmax(1.2f, s * 0.11f));
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    for (int k = 1; k <= 3; k++) {
        float rad = s * 0.18f * k + s * 0.06f;
        g.DrawArc(&pen, cx - rad, cy - rad, 2 * rad, 2 * rad, 225.0f, 90.0f);
    }
    float dot = std::fmax(1.2f, s * 0.07f);
    SolidBrush white(Color::White);
    g.FillEllipse(&white, cx - dot, cy - dot, 2 * dot, 2 * dot);
}

void BatteryIcon(Graphics& g, RectF r) {
    float bh = std::fmin(r.Height * 0.7f, r.Width * 0.5f), bw = r.Width * 0.88f;
    float by = r.Y + (r.Height - bh) / 2;
    Pen pen(Color::White, std::fmax(1.0f, bh * 0.1f));
    GraphicsPath path;
    RoundPath(path, RectF(r.X, by, bw, bh), bh * 0.2f);
    g.DrawPath(&pen, &path);
    float in = std::fmax(1.5f, bh * 0.18f);
    SolidBrush white(Color::White);
    g.FillRectangle(&white, r.X + in, by + in, (bw - 2 * in) * 0.86f, bh - 2 * in);
    g.FillRectangle(&white, r.X + bw + 1, by + bh * 0.32f, std::fmax(1.5f, r.Width * 0.07f), bh * 0.36f);
}

void Tri(Graphics& g, Brush& b, float cx, float cy, float w, float hh, bool right) {
    float d = right ? 1.0f : -1.0f;
    PointF pts[3] = {{cx - d * w / 2, cy - hh}, {cx - d * w / 2, cy + hh}, {cx + d * w / 2, cy}};
    g.FillPolygon(&b, pts, 3);
}

std::wstring NowTimeText() {
    WCHAR b[64] = L"";
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS | TIME_NOTIMEMARKER, nullptr, nullptr, b, 64);
    return b;
}

std::wstring TodayText() {
    WCHAR b[128] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"dddd, MMMM d", b, 128, nullptr);
    return b;
}

// One line of a lock screen part. The middle of its capitals sits at y, whatever the font's own line height.
void PartText(Graphics& g, const std::wstring& s, float x, float y, float em, bool semibold, bool center) {
    FontFamily display(L"Segoe UI Variable Display Semib"), plain(semibold ? L"Segoe UI Semibold" : L"Segoe UI");
    const FontFamily& family = semibold && em > 30 && display.IsAvailable() ? display : plain;
    const StringFormat* tight = StringFormat::GenericTypographic();
    GraphicsPath capital, path;
    RectF c, b;
    capital.AddString(L"H", -1, &family, FontStyleRegular, em, PointF(0, 0), tight);
    capital.GetBounds(&c);
    path.AddString(s.c_str(), -1, &family, FontStyleRegular, em, PointF(0, 0), tight);
    path.GetBounds(&b);
    Matrix move;
    move.Translate(x - b.X - (center ? b.Width / 2 : 0), y - c.Y - c.Height / 2);
    path.Transform(&move);
    SolidBrush white(Color::White);
    g.FillPath(&white, &path);
}

// Sizes and distances below are in DIP, read off a real Windows 11 lock screen.
bool PartArt(Graphics& g, const std::wstring& k, RectF r, float ph) {
    const float dip = (float)(ph / g_dipH), midX = r.X + r.Width / 2, midY = r.Y + r.Height / 2;
    const auto real = g_parts.boxes.find(k);
    const int font = real != g_parts.boxes.end() ? real->second[4] : 0;
    SolidBrush white(Color::White);
    if (k == L"@clock" || k == L"@date") {
        const bool clock = k == L"@clock";
        const float em = (float)(font ? font : clock ? g_clockSize * kPresetH : 20) * dip;
        // Windows shows these two texts a little above the middle of the box that it reports for them.
        PartText(g, clock ? NowTimeText() : TodayText(), midX, midY - 5.5f * dip, em, true, true);
    } else if (k == L"add widgets") {
        const float u = r.Height / 32, x = r.X + 19.5f * u, y = midY - u;
        GraphicsPath path;
        RoundPath(path, r, 4 * u);
        SolidBrush fill(Color(255, 44, 44, 44));
        g.FillPath(&fill, &path);
        Pen pen(Color::White, std::fmax(1.0f, u));
        g.DrawLine(&pen, x - 6.8f * u, y, x + 6.8f * u, y);
        g.DrawLine(&pen, x, y - 6.8f * u, x, y + 6.8f * u);
        PartText(g, L"Add widgets", r.X + 36 * u, midY, 14 * u, false, false);
    } else if (k == L"@media") {
        const float u = r.Height / 63, right = r.X + r.Width, y = midY + u;
        GraphicsPath path;
        RoundPath(path, r, 8 * u);
        SolidBrush fill(Color(255, 36, 36, 36));
        g.FillPath(&fill, &path);
        const RectF art(r.X + 7.3f * u, r.Y + 10 * u, 44 * u, 44 * u);
        LinearGradientBrush cover(art, Color(255, 120, 200, 240), Color(255, 40, 110, 190), 45.0f);
        g.FillRectangle(&cover, art);
        PartText(g, L"Step On Me", r.X + 58.7f * u, r.Y + 25 * u, 14 * u, true, false);
        PartText(g, L"The Cardigans", r.X + 59.7f * u, r.Y + 41.2f * u, 12 * u, false, false);
        for (const float side : {-4.0f, 4.0f}) {
            Tri(g, white, right - (78.4f + side) * u, y, 8 * u, 6.6f * u, false);
            Tri(g, white, right - (14.8f + side) * u, y, 8 * u, 6.6f * u, true);
            g.FillRectangle(&white, right - (47.2f + side * 1.4f + 3.2f) * u, y - 9.2f * u, 6.4f * u, 18.4f * u);
        }
    } else if (k == L"@battery") {
        BatteryIcon(g, RectF(r.X, r.Y, 22.4f * dip, r.Height));
        const std::wstring percent = builtin::Value(L"battery").value_or(L"");
        PartText(g, (percent.empty() ? L"100" : percent) + L"%", r.X + 26 * dip, midY, 18 * dip, false, false);
    } else if (k == L"@status") {
        WifiIcon(g, RectF(r.X, r.Y, 18.4f * dip, r.Height));
        PartArt(g, L"@battery", RectF(r.X + 38.4f * dip, r.Y, r.Width - 38.4f * dip, r.Height), ph);
    } else {
        return false;
    }
    return true;
}

bool ElementArt(Graphics& g, const std::wstring& match, RectF r, bool mini, float ph) {
    std::wstring k = Lower(match);
    if (!mini && PartArt(g, k, r, ph)) return true;
    float h = r.Height;
    Color white(255, 255, 255, 255);
    SolidBrush wb(white);
    if (k == L"@clock") {
        Str(g, L"12", r, h * 0.62f, white, FontStyleRegular, true, L"Segoe UI Semibold");
    } else if (k == L"@date") {
        Str(g, L"Mon", r, h * 0.5f, white, FontStyleBold);
    } else if (k == L"@pin") {
        const float dot = h * 0.04f, gap = h * 0.11f, cx = r.X + r.Width / 2;
        for (int row = 0; row < 4; row++) {
            for (int col = -1; col <= 1; col++) {
                if (row == 3 && col) continue;
                g.FillEllipse(&wb, cx + col * gap - dot, r.Y + row * gap, dot * 2, dot * 2);
            }
        }
        Str(g, mini ? L"" : L"Enter your PIN", RectF(r.X - r.Width, r.Y + h * 0.65f, r.Width * 3, h * 0.35f),
            std::fmax(5.0f, h * 0.22f), white, FontStyleBold);
    } else if (k == L"add widgets") {
        GraphicsPath path;
        RoundPath(path, r, h * 0.25f);
        SolidBrush fill(Color(225, 44, 44, 44));
        g.FillPath(&fill, &path);
        Str(g, L"+", r, h * 0.9f, white, FontStyleBold);
    } else if (k == L"@media") {
        GraphicsPath path;
        RoundPath(path, r, h * 0.18f);
        SolidBrush fill(Color(225, 40, 40, 40));
        g.FillPath(&fill, &path);
        RectF art(r.X + h * 0.12f, r.Y + h * 0.12f, h * 0.76f, h * 0.76f);
        LinearGradientBrush ab(art, Color(255, 120, 200, 240), Color(255, 40, 110, 190), 45.0f);
        g.FillRectangle(&ab, art);
        float cy = r.Y + h / 2, s = h * 0.17f, right = r.X + r.Width;
        Tri(g, wb, right - h * 1.8f - s * 0.35f, cy, s, s * 0.6f, false);
        Tri(g, wb, right - h * 1.8f + s * 0.35f, cy, s, s * 0.6f, false);
        g.FillRectangle(&wb, right - h * 1.15f - s * 0.45f, cy - s * 0.65f, s * 0.32f, s * 1.3f);
        g.FillRectangle(&wb, right - h * 1.15f + s * 0.13f, cy - s * 0.65f, s * 0.32f, s * 1.3f);
        Tri(g, wb, right - h * 0.5f - s * 0.35f, cy, s, s * 0.6f, true);
        Tri(g, wb, right - h * 0.5f + s * 0.35f, cy, s, s * 0.6f, true);
    } else if (k == L"@network") {
        WifiIcon(g, r);
    } else if (k == L"@battery") {
        BatteryIcon(g, r);
    } else if (k == L"@status") {
        ElementArt(g, L"@network", RectF(r.X, r.Y, r.Width * 0.3f, h), mini, ph);
        ElementArt(g, L"@battery", RectF(r.X + r.Width * 0.34f, r.Y, r.Width * 0.66f, h), mini, ph);
    } else {
        return false;
    }
    return true;
}

SIZE PanelSize() {
    RECT rc;
    GetClientRect(g_panel, &rc);
    return {rc.right, rc.bottom};
}


void AddGlyph(GraphicsPath& path, const char* d, float ox, float oy, float scale) {
    PointF at;
    char cmd = 0;
    auto point = [&]() {
        char* end;
        const float x = strtof(d, &end);
        d = end;
        const float y = strtof(d, &end);
        d = end;
        return PointF(ox + x * scale, oy + y * scale);
    };
    while (*d) {
        if (*d == ' ' || *d == ',') { d++; continue; }
        if ((*d >= 'A' && *d <= 'Z')) cmd = *d++;
        if (cmd == 'Z') { path.CloseFigure(); cmd = 0; continue; }
        if (cmd == 'M') { path.StartFigure(); at = point(); cmd = 'L'; }
        else if (cmd == 'L') { PointF to = point(); path.AddLine(at, to); at = to; }
        else if (cmd == 'Q') {
            PointF c = point(), to = point();
            path.AddBezier(at, PointF(at.X + (c.X - at.X) * 2 / 3, at.Y + (c.Y - at.Y) * 2 / 3),
                           PointF(to.X + (c.X - to.X) * 2 / 3, to.Y + (c.Y - to.Y) * 2 / 3), to);
            at = to;
        } else if (cmd == 'C') {
            PointF a = point(), b = point(), to = point();
            path.AddBezier(at, a, b, to);
            at = to;
        } else break;
    }
}

void Paint(Graphics& g, GraphicsPath& path, Color color, bool clear) {
    if (clear) {
        Pen pen(color, 1.0f);
        g.DrawPath(&pen, &path);
    } else {
        SolidBrush brush(color);
        g.FillPath(&brush, &path);
    }
}

int g_glass = -1;

void GlassPath(Graphics& g, GraphicsPath& path, Color color, const wchar_t* glassStyle, bool clear) {
    const int level = clockkit::ClearLevel(g_glass >= 0 ? g_glass : clockkit::GetEffectiveLiquidGlass(glassStyle),
                                           clear);
    if (clear) {
        Pen thin(Color(color.GetA(), 255, 255, 255), 1.0f);
        g.DrawPath(&thin, &path);
        return;
    }
    RectF b;
    path.GetBounds(&b);
    if (level <= 0 || b.Width < 1 || b.Height < 1) {
        SolidBrush solid(color);
        g.FillPath(&solid, &path);
        return;
    }
    const float t = std::fmin(level, 100) / 100.0f, extra = std::fmax(0, level - 100) / 100.0f;
    const float fade = color.GetA() / 255.0f;
    auto mix = [](float from, float to, float k) { return from + (to - from) * k; };
    auto stop = [&](float crystal, float glassy, bool lit) {
        const float al = mix(mix((float)color.GetA(), crystal, t), glassy, extra) * fade;
        const float k = lit ? 0.45f * t : 0.0f;
        return Color((BYTE)al, (BYTE)mix(color.GetR(), 255, k), (BYTE)mix(color.GetG(), 255, k),
                     (BYTE)mix(color.GetB(), 255, k));
    };
    const Color colors[] = {stop(150, 185, true), stop(34, 115, false), stop(44, 100, false), stop(120, 155, true)};
    const REAL at[] = {0.0f, 0.28f, 0.72f, 1.0f};
    b.Inflate(1, 1);
    LinearGradientBrush fill(b, colors[0], colors[3], LinearGradientModeForwardDiagonal);
    fill.SetInterpolationColors(colors, at, 4);
    g.FillPath(&fill, &path);
    Pen rim(Color((BYTE)(190 * fade), 255, 255, 255), std::fmax(1.0f, b.Height * 0.012f));
    rim.SetLineJoin(LineJoinRound);
    g.DrawPath(&rim, &path);
}

void GlassText(Graphics& g, const std::wstring& text, PCWSTR family, int style, float px, RectF box, Color color,
               const wchar_t* glassStyle, bool clear = false) {
    FontFamily named(family);
    FontFamily fam(named.IsAvailable() ? family : L"Segoe UI");
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    sf.SetFormatFlags(StringFormatFlagsNoWrap);
    GraphicsPath path;
    path.AddString(text.c_str(), -1, &fam, style, std::fmax(1.0f, px), box, &sf);
    GlassPath(g, path, color, glassStyle, clear);
}

std::wstring g_retroPaint;
bool g_sharpPaint = false;
int g_linesPaint = 4;
std::wstring g_autoPaint;
int g_hiddenPaint = 0;
PlayerTune g_tunePaint;

struct EditorSong : lyricsw::SongData {
    wf::IAsyncOperation<wss::IRandomAccessStreamWithContentType> thumb{nullptr};
    wss::DataReader reader{nullptr};
    wss::DataReaderLoadOperation load{nullptr};
    std::unique_ptr<Bitmap> art;
    std::wstring title, artist;
    int recheck = 0;
};
std::unique_ptr<EditorSong> g_song;

uint32_t CoverColor() {
    if (!g_song || !g_song->art) return 0x8A4FD0;
    Bitmap small(16, 16, PixelFormat32bppARGB);
    Graphics(&small).DrawImage(g_song->art.get(), 0, 0, 16, 16);
    uint32_t pixels[256] = {};
    for (int i = 0; i < 256; i++) {
        Color c;
        small.GetPixel(i % 16, i / 16, &c);
        pixels[i] = c.GetValue();
    }
    return lyricsw::Dominant(reinterpret_cast<const uint8_t*>(pixels), 256);
}

double SongPosition() {
    if (!g_song) return 0;
    double at = g_song->position;
    if (g_song->playing) at += std::chrono::duration<double>(std::chrono::steady_clock::now() - g_song->stamp).count();
    return g_song->songLength > 0 ? std::fmin(at, g_song->songLength) : at;
}

void PollSong() {
    try {
        if (!g_song) g_song = std::make_unique<EditorSong>();
        EditorSong& song = *g_song;
        if (!song.manager) {
            if (!song.request) song.request = retro::Manager::RequestAsync();
            if (song.request.Status() != wf::AsyncStatus::Completed) return;
            song.manager = song.request.GetResults();
        }
        auto session = song.manager.GetCurrentSession();
        if (!session) {
            song.key.clear();
            song.title.clear();
            song.artist.clear();
            song.lines.clear();
            song.art.reset();
            song.playing = false;
            song.position = song.songLength = 0;
            return;
        }
        auto t = session.GetTimelineProperties();
        auto seconds = [](wf::TimeSpan span) { return std::chrono::duration<double>(span).count(); };
        song.playing = session.GetPlaybackInfo().PlaybackStatus() ==
            retro::wmctl::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        song.songLength = seconds(t.EndTime() - t.StartTime());
        song.position = seconds(t.Position() - t.StartTime());
        if (song.playing) song.position += seconds(std::chrono::duration_cast<wf::TimeSpan>(winrt::clock::now() - t.LastUpdatedTime()));
        song.stamp = std::chrono::steady_clock::now();

        if (!song.props) song.props = session.TryGetMediaPropertiesAsync();
        if (song.props.Status() != wf::AsyncStatus::Started) {
            if (song.props.Status() == wf::AsyncStatus::Completed) {
                if (auto p = song.props.GetResults()) {
                    const std::wstring title = p.Title().c_str(), artist = p.Artist().c_str();
                    if (artist + L'\x1f' + title != song.key) {
                        song.key = artist + L'\x1f' + title;
                        song.title = title;
                        song.artist = artist;
                        song.art.reset();
                        song.load = nullptr;
                        song.reader = nullptr;
                        song.thumb = nullptr;
                        if (auto reference = p.Thumbnail()) song.thumb = reference.OpenReadAsync();
                        lyricsw::NewSong(song, title, artist);
                        song.recheck = 4;
                    } else if (song.recheck > 0 && --song.recheck == 0) {
                        song.load = nullptr;
                        song.reader = nullptr;
                        song.thumb = nullptr;
                        if (auto reference = p.Thumbnail()) song.thumb = reference.OpenReadAsync();
                    }
                }
            }
            song.props = nullptr;
        }
        if (song.thumb && song.thumb.Status() != wf::AsyncStatus::Started) {
            if (song.thumb.Status() == wf::AsyncStatus::Completed) {
                auto stream = song.thumb.GetResults();
                song.reader = wss::DataReader(stream);
                song.load = song.reader.LoadAsync((uint32_t)stream.Size());
            }
            song.thumb = nullptr;
        }
        if (song.load && song.load.Status() != wf::AsyncStatus::Started) {
            if (song.load.Status() == wf::AsyncStatus::Completed && song.reader.UnconsumedBufferLength()) {
                std::vector<uint8_t> bytes(song.reader.UnconsumedBufferLength());
                song.reader.ReadBytes(bytes);
                if (IStream* stream = SHCreateMemStream(bytes.data(), (UINT)bytes.size())) {
                    {
                        Bitmap source(stream);
                        if (source.GetLastStatus() == Ok) {
                            song.art = std::make_unique<Bitmap>(180, 180, PixelFormat32bppPARGB);
                            Graphics g(song.art.get());
                            g.DrawImage(&source, 0, 0, 180, 180);
                        }
                    }
                    stream->Release();
                }
            }
            song.load = nullptr;
            song.reader = nullptr;
        }
        if (song.searching) lyricsw::StepSearch(song);
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Editor song preview failed (0x%08X)", (uint32_t)e.code());
        g_song.reset();
    }
}

SizeF DrawSpotify(Graphics* g, float px, PointF c) {
    const EditorSong* song = g_song && !g_song->title.empty() ? g_song.get() : nullptr;
    SpotState state;
    state.title = song ? song->title : L"Song title";
    state.artist = song ? song->artist : L"Artist";
    const double length = song ? song->songLength : 0, at = SongPosition();
    state.at = lyricsw::Time(at);
    state.end = lyricsw::Time(length);
    state.done = length > 0 ? Clamp01(at / length) : 0.62;
    state.playing = song && song->playing;
    state.shuffle = true;
    state.sharp = g_sharpPaint;
    state.colors = g_autoPaint.rfind(L"album", 0) == 0 ? spot::AlbumColors(CoverColor()) : g_retroPaint;
    state.bg = SpotBackground(g_autoPaint);
    if (state.bg == L"black") {
        state.colors = retro::SetColor(state.colors, 0, L"000000", kSpotParts);
    } else if (state.bg == L"cover") {
        state.colors = retro::SetColor(state.colors, 0, spot::AlbumColors(CoverColor()).substr(0, 6), kSpotParts);
    }
    const SpotScene scene = MakeSpotify(state, g_tunePaint);
    const float w = px * 11, k = w / 320, h = (float)scene.height * k;
    if (!g) return SizeF(w, h);
    const float x = c.X - w / 2, y = c.Y - h / 2;
    auto solid = [](uint32_t rgb) { return Color(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255); };
    if (SpotLayered(state.bg) && state.bg != L"clear") {
        const RectF card(x, y, w, h);
        GraphicsPath path;
        if (state.sharp) path.AddRectangle(card);
        else RoundPath(path, card, 12 * k);
        if (state.bg.rfind(L"blur", 0) == 0) {
            const int sizes[] = {48, 24, 12, 6};
            const int step = state.bg.size() == 5 ? std::clamp(state.bg[4] - L'1', 0, 3) : 1;
            if (song && song->art) {
                Bitmap small(sizes[step], sizes[step], PixelFormat32bppPARGB);
                Graphics(&small).DrawImage(song->art.get(), 0, 0, sizes[step], sizes[step]);
                const GraphicsState saved = g->Save();
                g->SetClip(&path, CombineModeIntersect);
                g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
                const float side = std::fmax(w, h);
                g->DrawImage(&small, RectF(c.X - side / 2, c.Y - side / 2, side, side));
                g->Restore(saved);
            }
            SolidBrush scrim(Color(110, 0, 0, 0));
            g->FillPath(&scrim, &path);
        } else {
            const Color tint = solid(SpotColor(state.colors, 0, 0x1F1F1F));
            const bool liquid = state.bg == L"liquid";
            SolidBrush face(Color(liquid ? 60 : 95, tint.GetR(), tint.GetG(), tint.GetB()));
            g->FillPath(&face, &path);
            Pen rim(Color(liquid ? 170 : 60, 255, 255, 255), std::fmax(1.0f, (liquid ? 2 : 1) * k));
            g->DrawPath(&rim, &path);
        }
    }
    for (const auto& s : scene.shapes) {
        const RectF r(x + (float)s.x * k, y + (float)s.y * k, (float)s.w * k, (float)s.h * k);
        std::vector<PointF> points;
        for (const auto& pt : s.points) points.push_back(PointF(x + (float)pt.first * k, y + (float)pt.second * k));
        if (s.kind == SpotShape::Box || s.kind == SpotShape::Art) {
            GraphicsPath path;
            if (s.r > 0) RoundPath(path, r, (float)s.r * k);
            else path.AddRectangle(r);
            if (s.kind == SpotShape::Art && song && song->art) {
                const GraphicsState saved = g->Save();
                g->SetClip(&path, CombineModeIntersect);
                g->DrawImage(song->art.get(), r);
                g->Restore(saved);
            } else if (s.color2) {
                LinearGradientBrush brush(r, solid(s.color), solid(s.color2), LinearGradientModeHorizontal);
                g->FillPath(&brush, &path);
            } else {
                SolidBrush brush(solid(s.kind == SpotShape::Art ? 0x2A2A2A : s.color));
                g->FillPath(&brush, &path);
            }
        } else if (s.kind == SpotShape::Text) {
            FontFamily family(L"Segoe UI");
            Font font(&family, std::fmax(1.0f, (float)s.r * k), s.bold ? FontStyleBold : FontStyleRegular, UnitPixel);
            StringFormat format(StringFormat::GenericTypographic());
            format.SetFormatFlags(format.GetFormatFlags() | StringFormatFlagsNoWrap);
            format.SetTrimming(StringTrimmingEllipsisCharacter);
            SolidBrush brush(solid(s.color));
            g->DrawString(s.text.c_str(), -1, &font, r, &format, &brush);
        } else if (s.kind == SpotShape::Fill) {
            SolidBrush brush(solid(s.color));
            g->FillPolygon(&brush, points.data(), (INT)points.size());
        } else {
            Pen pen(solid(s.color), (float)s.r * k);
            g->DrawLines(&pen, points.data(), (INT)points.size());
        }
    }
    return SizeF(w, h);
}

struct Shot {
    std::wstring xaml, error;
    std::shared_ptr<Bitmap> bmp;
};
std::map<std::wstring, Shot> g_shots;
bool g_shotBusy = false;
HWND g_shotWindow = nullptr;
wuxh::WindowsXamlManager g_xamlManager{nullptr};
wuxh::DesktopWindowXamlSource g_island{nullptr};

struct IslandNative : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE AttachToWindow(HWND parent) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_WindowHandle(HWND* child) = 0;
};
const GUID kIslandNative = {0x3cbcf1bf, 0x2f76, 0x4e9c, {0x96, 0xab, 0xe8, 0x4b, 0x37, 0x97, 0x25, 0x54}};

void StartIsland() {
    if (g_island) return;
    if (!g_xamlManager) g_xamlManager = wuxh::WindowsXamlManager::InitializeForCurrentThread();
    if (!g_shotWindow) {
        g_shotWindow = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"STATIC", L"", WS_POPUP,
                                       -32000, -32000, 800, 800, nullptr, nullptr, nullptr, nullptr);
        const BOOL cloak = TRUE;
        const bool cloaked = SUCCEEDED(DwmSetWindowAttribute(g_shotWindow, DWMWA_CLOAK, &cloak, sizeof(cloak)));
        ShowWindow(g_shotWindow, SW_SHOWNOACTIVATE);
        if (cloaked) SetWindowPos(g_shotWindow, HWND_BOTTOM, 0, 0, 800, 800, SWP_NOACTIVATE);
    }
    wuxh::DesktopWindowXamlSource island;
    winrt::com_ptr<IslandNative> native;
    winrt::check_hresult(static_cast<::IUnknown*>(winrt::get_unknown(island))
                             ->QueryInterface(kIslandNative, native.put_void()));
    winrt::check_hresult(native->AttachToWindow(g_shotWindow));
    HWND child = nullptr;
    winrt::check_hresult(native->get_WindowHandle(&child));
    SetWindowPos(child, nullptr, 0, 0, 800, 800, SWP_NOZORDER | SWP_SHOWWINDOW | SWP_NOACTIVATE);
    g_island = island;
}

winrt::fire_and_forget RenderShot(std::wstring name, std::wstring xaml) {
    g_shotBusy = true;
    std::wstring error;
    std::shared_ptr<Bitmap> bmp;
    try {
        winrt::apartment_context ui;
        StartIsland();
        auto root = wux::Markup::XamlReader::Load(xaml).try_as<wux::FrameworkElement>();
        if (!root) {
            error = L"the top element must be visible, such as Grid or Canvas";
        } else {
            wuxc::Viewbox view;
            view.Width(600);
            view.MaxHeight(800);
            view.Child(root);
            builtin::ApplyArt(root);
            builtin::ApplyFiles(root, name);
            wuxc::Canvas host;
            host.Children().Append(view);
            g_island.Content(host);
            co_await winrt::resume_after(std::chrono::milliseconds(200));
            co_await ui;
            wuxi::RenderTargetBitmap target;
            co_await target.RenderAsync(view);
            auto buffer = co_await target.GetPixelsAsync();
            const int w = target.PixelWidth(), h = target.PixelHeight();
            std::vector<uint8_t> bytes(buffer.Length());
            wss::DataReader::FromBuffer(buffer).ReadBytes(bytes);
            if (w > 0 && h > 0 && bytes.size() >= (size_t)w * h * 4) {
                auto made = std::make_shared<Bitmap>(w, h, PixelFormat32bppPARGB);
                BitmapData data{};
                Rect all(0, 0, w, h);
                if (made->LockBits(&all, ImageLockModeWrite, PixelFormat32bppPARGB, &data) == Ok) {
                    for (int y = 0; y < h; y++) {
                        memcpy((BYTE*)data.Scan0 + (ptrdiff_t)y * data.Stride, bytes.data() + (size_t)y * w * 4,
                               (size_t)w * 4);
                    }
                    made->UnlockBits(&data);
                    bmp = made;
                }
            }
        }
    } catch (winrt::hresult_error const& e) {
        error = e.message().c_str();
        DiagLog(L"Editor widget preview failed (0x%08X)", (uint32_t)e.code());
    } catch (...) {
        error = L"preview failed";
    }
    Shot& shot = g_shots[name];
    if (!bmp && error.empty()) {
        error = L"preview came out empty";
        shot.xaml.clear();
    }
    shot.bmp = bmp;
    shot.error = error;
    g_shotBusy = false;
    if (g_form) InvalidateRect(g_panel, nullptr, FALSE);
}

void RefreshShots() {
    if (g_shotBusy) return;
    static std::wstring last;
    auto next = g_shots.upper_bound(last);
    for (size_t n = 0; n < g_shots.size(); n++, ++next) {
        if (next == g_shots.end()) next = g_shots.begin();
        const std::wstring& name = next->first;
        Shot& shot = next->second;
        std::wstring error, noData, xaml;
        if (custom::SafeName(name)) xaml = ReadTextFileUtf8(ResolvePath(name), error);
        else error = L"use a file in the content folder";
        if (!error.empty()) {
            shot = {L"", error, nullptr};
            continue;
        }
        if (custom::IsWid(name)) xaml = custom::WidXaml(name, xaml);
        xaml = custom::Fill(ExpandClock(xaml, true), ReadTextFileUtf8(ResolvePath(custom::DataName(name)), noData));
        const std::wstring key = xaml + builtin::ArtKey(xaml);
        if (key == shot.xaml) continue;
        shot.xaml = key;
        last = name;
        RenderShot(name, xaml);
        return;
    }
}

void CloseShots() {
    MSG msg;
    auto pump = [&] {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    };
    for (int i = 0; i < 300 && g_shotBusy; i++, Sleep(10)) pump();
    g_shots.clear();
    builtin::Reset();
    try {
        if (g_island) g_island.Close();
        g_island = nullptr;
        if (g_xamlManager) g_xamlManager.Close();
        g_xamlManager = nullptr;
    } catch (...) {
    }
    if (g_shotWindow) DestroyWindow(g_shotWindow);
    g_shotWindow = nullptr;
    pump();
}

SizeF ClockArt(Graphics* g, const std::wstring& kind, const std::wstring& time, float px, PointF c, Color color, bool clear) {
    const BYTE alpha = color.GetA();
    if (kind == L"spotify") return DrawSpotify(g, px, c);
    if (kind == L"xaml") {
        const Shot& shot = g_shots[time];
        const float w = px * 14;
        const float h = shot.bmp ? w * shot.bmp->GetHeight() / shot.bmp->GetWidth() : w / 2;
        if (g) {
            const RectF box(c.X - w / 2, c.Y - h / 2, w, h);
            if (shot.bmp) {
                ColorMatrix fade{{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                  {0, 0, 0, alpha / 255.0f, 0}, {0, 0, 0, 0, 1}}};
                ImageAttributes attributes;
                attributes.SetColorMatrix(&fade);
                g->DrawImage(shot.bmp.get(), box, 0, 0, (REAL)shot.bmp->GetWidth(), (REAL)shot.bmp->GetHeight(),
                             UnitPixel, &attributes);
            } else {
                Pen pen(Color(alpha, 120, 200, 255), 1);
                pen.SetDashStyle(DashStyleDash);
                g->DrawRectangle(&pen, box);
                FontFamily family(L"Segoe UI");
                Font font(&family, std::fmax(8.0f, px * 0.6f), FontStyleRegular, UnitPixel);
                SolidBrush brush(Color(alpha, 255, 255, 255));
                StringFormat center;
                center.SetAlignment(StringAlignmentCenter);
                center.SetLineAlignment(StringAlignmentCenter);
                const std::wstring label = shot.error.empty() ? time : time + L": " + shot.error;
                g->DrawString(label.c_str(), -1, &font, box, &center, &brush);
            }
        }
        return SizeF(w, h);
    }
    if (kind == L"viz") {
        viz::Look look = viz::Parse(g_retroPaint);
        const float base = px * 14, k = base / (float)viz::kW, h = (float)viz::Height(look) * k;
        const float w = base * viz::Length(look) / 100;
        if (g) {
            const float x = c.X - w / 2, y = c.Y - h / 2;
            if (look.mode == viz::kAlbum && g_song && g_song->art) {
                const uint32_t cover = CoverColor();
                look.a = lyricsw::Mix(cover, 0xFFFFFF, 0.35);
                look.b = lyricsw::Mix(cover, 0xFFFFFF, 0.7);
            }
            const int count = viz::kBars * viz::Length(look) / 100;
            auto col = [&](int i) {
                const uint32_t rgb = viz::Shade(look, i, count, 0);
                return Color(255, (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
            };
            double level[viz::kBars];
            for (int i = 0; i < viz::kBars; i++) level[i] = viz::Level(i, 1.3, 0.8);
            if (look.style == 4) {
                for (int i = 0; i < viz::kBars; i++) {
                    const auto e = viz::Spoke(i, level[i]);
                    Pen pen(col(i), 5 * k);
                    g->DrawLine(&pen, x + (float)e.first.x * k, y + (float)e.first.y * k,
                                x + (float)e.second.x * k, y + (float)e.second.y * k);
                }
            } else {
                viz::Layout(look.style, viz::Stretch(level, viz::Length(look)), viz::Height(look), [&](int i, double bx, double by, double bw, double bh, bool round) {
                    SolidBrush brush(col(i));
                    const RectF r(x + (float)bx * k, y + (float)by * k, (float)bw * k, (float)bh * k);
                    if (!round) {
                        g->FillRectangle(&brush, r);
                        return;
                    }
                    GraphicsPath path;
                    RoundPath(path, r, (float)bw * k / 2);
                    g->FillPath(&brush, &path);
                });
            }
        }
        return SizeF(w, h);
    }
    if (kind == L"retro") {
        const float w = px * 9, k = w / 300, h = 176 * k;
        if (g) {
            const float x = c.X - w / 2, y = c.Y - h / 2;
            const retro::Palette pal = retro::Colors(g_retroPaint);
            auto col = [&](int i) { return Color(255, (pal[i] >> 16) & 255, (pal[i] >> 8) & 255, pal[i] & 255); };
            auto fill = [&](int part, float bx, float by, float bw, float bh) {
                SolidBrush brush(col(part));
                const float radius = part == 0 ? 22.0f : part == 2 ? 10.0f : (part == 7 || part == 8) ? 7.0f : 0.0f;
                if (g_sharpPaint || radius == 0) {
                    g->FillRectangle(&brush, x + bx * k, y + by * k, bw * k, bh * k);
                    return;
                }
                GraphicsPath path;
                RoundPath(path, RectF(x + bx * k, y + by * k, bw * k, bh * k), radius * k);
                g->FillPath(&brush, &path);
            };
            auto text = [&](int part, PCWSTR t, PCWSTR face, float size, float bx, float by) {
                FontFamily fam(face);
                Font font(&fam, std::fmax(1.0f, size * k), FontStyleRegular, UnitPixel);
                SolidBrush brush(col(part));
                g->DrawString(t, -1, &font, PointF(x + bx * k, y + by * k), &brush);
            };
            fill(0, 0, 0, 300, 176);
            fill(1, 26, 16, 250, 68);
            fill(2, 24, 14, 250, 68);
            text(3, L"SONG TITLE", L"Consolas", 19, 36, 24);
            text(4, L"ARTIST", L"Consolas", 11, 36, 50);
            const float level[] = {24, 36, 30, 40};
            for (int i = 0; i < 4; i++) {
                fill(6, 212.0f + i * 14, 26, 10, 44);
                fill(5, 212.0f + i * 14, 70 - level[i], 10, level[i]);
            }
            PCWSTR glyphs[] = {L"\uE768", L"\uE769", L"\uE71A", L"\uE892", L"\uE893"};
            for (int i = 0; i < 5; i++) {
                const float bx = 24.0f + i * 50;
                fill(1, bx, 94, 48, 30);
                fill(9, bx, 94, 47, 29);
                fill(i == 0 ? 8 : 7, bx, 94, 45, 27);
                text(10, glyphs[i], L"Segoe MDL2 Assets", 11 * (float)g_tunePaint.Buttons(), bx + 15, 102);
            }
            const float barW = 250 * (float)std::min(1.0, g_tunePaint.Length()), barH = 18 * (float)g_tunePaint.Thick(),
                        barX = 24 + (250 - barW) / 2;
            fill(1, barX + 2, 137, barW, barH);
            fill(12, barX, 135, barW, barH);
            fill(11, barX + 3, 138, barW * 0.36f, barH - 6);
        }
        return SizeF(w, h);
    }
    if (kind == L"lyrics") {
        const int lines = g_linesPaint;
        const float top = (float)lyricsw::StageHeight(lines, g_hiddenPaint),
                    total = (float)lyricsw::TotalHeight(lines, g_hiddenPaint, g_tunePaint);
        const PlayerLayout pl = LayoutPlayer(top, g_tunePaint);
        const float w = px * 16, k = w / 600, h = total * k;
        if (g) {
            const float x = c.X - w / 2, y = c.Y - h / 2;
            lyricsw::Palette pal = lyricsw::Colors(g_retroPaint);
            if (g_autoPaint == L"album")
                pal = lyricsw::Tint(pal, CoverColor());
            auto col = [&](int i) { return Color(255, (pal[i] >> 16) & 255, (pal[i] >> 8) & 255, pal[i] & 255); };
            auto box = [&](Color fill, float bx, float by, float bw, float bh, float radius) {
                SolidBrush brush(fill);
                GraphicsPath path;
                const RectF r(x + bx * k, y + by * k, bw * k, bh * k);
                if (g_sharpPaint) path.AddRectangle(r);
                else RoundPath(path, r, radius * k);
                g->FillPath(&brush, &path);
            };
            auto text = [&](int part, PCWSTR t, float size, float bx, float by, float bw, bool center,
                            int style = FontStyleRegular, BYTE strength = 255) {
                FontFamily family(L"Segoe UI");
                Font font(&family, std::fmax(1.0f, size * k), style, UnitPixel);
                StringFormat format(StringFormat::GenericTypographic());
                format.SetFormatFlags(format.GetFormatFlags() | StringFormatFlagsNoWrap);
                format.SetTrimming(StringTrimmingEllipsisCharacter);
                format.SetAlignment(center ? StringAlignmentCenter : StringAlignmentNear);
                const Color solid = col(part);
                SolidBrush brush(Color(strength, solid.GetR(), solid.GetG(), solid.GetB()));
                g->DrawString(t, -1, &font, RectF(x + bx * k, y + by * k, bw * k, size * 1.4f * k), &format, &brush);
            };
            auto shown = [&](int part) { return !(g_hiddenPaint & (1 << part)); };
            if (shown(8) && pal[8] != lyricsw::kNone) box(col(8), 0, 0, 600, total, 18);
            const EditorSong* song = g_song && !g_song->title.empty() ? g_song.get() : nullptr;
            const double at = SongPosition();
            const int before = lyricsw::Before(lines);
            if (shown(0)) {
                if (song && !song->lines.empty()) {
                    int active = -1;
                    while (active + 1 < (int)song->lines.size() && song->lines[active + 1].first <= at) active++;
                    const int focus = active < 0 ? 0 : active;
                    FontFamily family(L"Segoe UI");
                    Font font(&family, std::fmax(1.0f, 28 * k), FontStyleBold, UnitPixel);
                    StringFormat format(StringFormat::GenericTypographic());
                    format.SetAlignment(StringAlignmentCenter);
                    float ly = 8;
                    for (int i = focus - before; i < focus - before + lines; i++) {
                        if (i < 0) {
                            ly += (float)lyricsw::kLine;
                            continue;
                        }
                        if (i >= (int)song->lines.size()) break;
                        const std::wstring text = song->lines[i].second.empty() ? L"\u266A" : song->lines[i].second;
                        RectF size;
                        g->MeasureString(text.c_str(), -1, &font, RectF(0, 0, 560 * k, 4000), &format, &size);
                        const float height = std::fmax(38.0f, size.Height / k);
                        if (i != focus && ly + height > top) break;
                        const Color solid = col(i == active ? 0 : 1);
                        const BYTE strength = i == active ? 255 : std::abs(i - focus) <= 1 ? 128 : 77;
                        SolidBrush brush(Color(strength, solid.GetR(), solid.GetG(), solid.GetB()));
                        g->DrawString(text.c_str(), -1, &font,
                                      RectF(x + 20 * k, y + ly * k, 560 * k, (height + 8) * k), &format, &brush);
                        ly += height + 16;
                    }
                } else {
                    for (int i = 0; i < lines; i++) {
                        const bool now = i == before;
                        const PCWSTR status = !song ? (now ? L"Play a song to preview it" : L"")
                            : now && song->searching ? L"Looking for lyrics..." : L"";
                        text(now ? 0 : 1, status, 28, 20, i * (float)lyricsw::kLine + 8, 560, true, FontStyleBold);
                    }
                }
            }
            const float art = (float)pl.art, artY = (float)pl.artY, textX = (float)pl.textX;
            if (shown(9)) {
                if (song && song->art) {
                    const GraphicsState state = g->Save();
                    const RectF area(x + 60 * k, y + artY * k, art * k, art * k);
                    GraphicsPath path;
                    if (g_sharpPaint) path.AddRectangle(area);
                    else RoundPath(path, area, 12 * k);
                    g->SetClip(&path);
                    g->DrawImage(song->art.get(), area);
                    g->Restore(state);
                } else {
                    box(Color(150, 40, 40, 48), 60, artY, art, art, 12);
                }
            }
            if (shown(2)) text(2, song ? song->artist.c_str() : L"Artist", 18, textX, (float)pl.artistY, 586 - textX, false);
            if (shown(3)) text(3, song ? song->title.c_str() : L"Song title", 27, textX, (float)pl.titleY, 600 - textX, false);
            const double length = song ? song->songLength : 0;
            const float barX = (float)pl.barX, barY = (float)pl.barY, barW = (float)pl.barW, barH = (float)pl.barH;
            if (shown(4)) {
                const std::wstring now = lyricsw::Time(at), end = lyricsw::Time(length);
                text(4, now.c_str(), (float)pl.numSize, (float)pl.atX, (float)pl.numY, (float)pl.numW, false);
                text(4, end.c_str(), (float)pl.numSize, (float)pl.lenX, (float)pl.numY, (float)pl.numW, false);
            }
            if (shown(6)) box(col(6), barX, barY, barW, barH, barH / 2);
            const float filled = length > 0 ? (float)(barW * Clamp01(at / length)) : 0;
            if (shown(5) && filled > barH) box(col(5), barX, barY, filled, barH, barH / 2);
            PCWSTR glyphs[] = {L"\uE892", L"\uE768", L"\uE893"};
            if (song && song->playing) glyphs[1] = L"\uE769";
            const float b = (float)g_tunePaint.Buttons(), bw = (float)pl.btnW, bh = (float)pl.btnH;
            for (int i = 0; i < 3 && shown(7); i++) {
                const float bx = 300 - bw / 2 + (i - 1) * (float)pl.pitch, by = (float)pl.btnY;
                if (!g_tunePaint.style) {
                    Str(*g, glyphs[i], RectF(x + bx * k, y + by * k, bw * k, bh * k), 18 * b * k, col(7),
                        FontStyleRegular, true, L"Segoe MDL2 Assets");
                    continue;
                }
                const float cx = x + (bx + bw / 2) * k, cy = y + (by + bh / 2) * k;
                Color ink = col(7);
                if (i == 1) {
                    SolidBrush circle(col(7));
                    g->FillEllipse(&circle, cx - bw / 2 * k, cy - bw / 2 * k, bw * k, bw * k);
                    ink = pal[8] != lyricsw::kNone ? col(8) : Color(255, 17, 17, 17);
                }
                SolidBrush fill(ink);
                for (const auto& points : ControlIcon(i == 1 && song && song->playing ? 3 : i)) {
                    std::vector<PointF> shape;
                    for (const auto& pt : points) {
                        shape.push_back(PointF(cx + (float)pt.first * b * k, cy + (float)pt.second * b * k));
                    }
                    g->FillPolygon(&fill, shape.data(), (INT)shape.size());
                }
            }
        }
        return SizeF(w, h);
    }
    if (kind == L"stencil" || kind == L"rails" || kind == L"tall") {
        const std::wstring style = kind == L"rails" ? L"glassPinstripe" : kind == L"tall" ? L"glassTower" : L"glassCutout";
        const float scale = px * (kind == L"tall" ? 2.6f : 1.0f) / 1000.0f, pad = 2.0f;
        float w = 0;
        for (wchar_t ch : time) w += (float)clockkit::GetVectorGlyph(style, ch).advanceRatio * 1000 * scale + 2 * pad;
        const SizeF size(w, 1000 * scale);
        if (g) {
            float x = c.X - w / 2;
            for (wchar_t ch : time) {
                const auto& glyph = clockkit::GetVectorGlyph(style, ch);
                GraphicsPath path;
                AddGlyph(path, glyph.pathData, x + pad, c.Y - size.Height / 2, scale);
                GlassPath(*g, path, color, style.c_str(), clear);
                x += (float)glyph.advanceRatio * 1000 * scale + 2 * pad;
            }
        }
        return size;
    }
    if (kind == L"flip" || kind == L"flipdark") {
        std::vector<std::wstring> cards(1);
        for (wchar_t ch : time) {
            if (ch == L':') cards.emplace_back();
            else cards.back() += ch;
        }
        const float cw = px * 1.18f, ch = px * 1.2f, gap = px * 0.12f;
        const SizeF size(cards.size() * (cw + gap) - gap, ch);
        if (g) {
            const bool dark = kind == L"flipdark";
            float x = c.X - size.Width / 2;
            for (auto& digits : cards) {
                RectF box(x, c.Y - ch / 2, cw, ch);
                GraphicsPath path;
                RoundPath(path, box, px * 0.11f);
                SolidBrush back(dark ? Color(242, 14, 14, 14) : Color(50, 255, 255, 255));
                g->FillPath(&back, &path);
                Str(*g, digits, box, px * 0.85f, dark ? Color(alpha, 185, 185, 185) : color, FontStyleBold);
                Pen seam(Color(dark ? 255 : 110, 0, 0, 0), std::fmax(1.0f, px * 0.012f));
                g->DrawLine(&seam, x, c.Y, x + cw, c.Y);
                x += cw + gap;
            }
        }
        return size;
    }
    if (kind == L"stacked") {
        const size_t colon = time.find(L':');
        const SizeF size(px * 1.3f, px * 1.9f);
        if (g) {
            Str(*g, time.substr(0, colon), RectF(c.X - px, c.Y - px * 0.95f, px * 2, px * 0.95f), px, color, FontStyleBold);
            Str(*g, time.substr(colon + 1, 2), RectF(c.X - px, c.Y, px * 2, px * 0.95f), px,
                Color((BYTE)(alpha * 2 / 3), color.GetR(), color.GetG(), color.GetB()), FontStyleBold);
        }
        return size;
    }
    if (kind == L"terminal") {
        const std::wstring banner = clockkit::BuildBlockBanner(time);
        FontFamily fam(L"Consolas");
        GraphicsPath path;
        path.AddString(banner.c_str(), -1, &fam, FontStyleRegular, std::fmax(2.0f, px * 0.175f), PointF(0, 0), StringFormat::GenericTypographic());
        RectF b;
        path.GetBounds(&b);
        const bool hasDate = clockkit::g_settings.showDateCapsule;
        const float dateH = hasDate ? px * 0.2f : 0.0f;
        const SizeF size(b.Width + px * 0.3f, b.Height + px * 0.3f + dateH);
        if (g) {
            const RectF card(c.X - size.Width / 2, c.Y - size.Height / 2, size.Width, size.Height);
            const int opacity = clockkit::g_settings.terminal.cardOpacity;
            const bool ownColor = color.GetR() != 255 || color.GetG() != 255 || color.GetB() != 255;
            const auto preset = clockkit::GetTerminalPalette(clockkit::g_settings.terminal.colorPreset).primary;
            const Color main = ownColor ? color : Color(alpha, preset.R, preset.G, preset.B);
            if (opacity > 0) {
                GraphicsPath frame;
                RoundPath(frame, card, std::fmin(12.0f, size.Height / 4));
                SolidBrush back(Color((BYTE)opacity, 8, 12, 20));
                g->FillPath(&back, &frame);
                Pen edge(Color((BYTE)std::fmin(65, opacity), main.GetR(), main.GetG(), main.GetB()), 1.0f);
                g->DrawPath(&edge, &frame);
            }
            Matrix move;
            move.Translate(c.X - b.X - b.Width / 2, card.Y + px * 0.15f - b.Y);
            path.Transform(&move);
            Paint(*g, path, main, false);
            if (hasDate) {
                Str(*g, clockkit::ArtDateText(), RectF(card.X, card.GetBottom() - dateH - px * 0.08f, card.Width, dateH),
                    px * 0.11f, Color(220, main.GetR(), main.GetG(), main.GetB()), FontStyleBold, true, L"Consolas");
            }
        }
        return size;
    }
    if (kind == L"neon") {
        const SizeF size(px * 3.1f, px * 1.5f);
        if (g) {
            RectF box(c.X - size.Width / 2, c.Y - size.Height / 2, size.Width, size.Height);
            SolidBrush back(Color(170, 18, 6, 8));
            g->FillRectangle(&back, box);
            Pen frame(Color(alpha, 139, 0, 0), std::fmax(1.0f, px * 0.03f));
            g->DrawRectangle(&frame, box);
            FontFamily fam(L"Consolas");
            StringFormat sf;
            sf.SetAlignment(StringAlignmentCenter);
            sf.SetLineAlignment(StringAlignmentCenter);
            sf.SetFormatFlags(StringFormatFlagsNoWrap);
            GraphicsPath path;
            path.AddString(time.c_str(), -1, &fam, FontStyleBold, px, box, &sf);
            Pen glow(Color(70, 200, 20, 20), std::fmax(2.0f, px * 0.09f));
            glow.SetLineJoin(LineJoinRound);
            g->DrawPath(&glow, &path);
            Paint(*g, path, Color(alpha, 255, 248, 231), false);
        }
        return size;
    }
    const auto& cfg = clockkit::g_settings.clearline;
    const bool hasDate = clockkit::g_settings.showDateCapsule;
    const float dateH = hasDate ? px * 0.22f : 0.0f;
    const SizeF size(px * 3.0f, dateH + px * 1.33f);
    if (g) {
        const float left = c.X - size.Width / 2, top = c.Y - size.Height / 2;
        if (hasDate) {
            Str(*g, clockkit::ArtDateText(), RectF(left, top, size.Width, dateH), px * 0.16f, color, FontStyleBold);
        }
        GlassText(*g, time, cfg.fontFamily.empty() ? L"Segoe UI Semibold" : cfg.fontFamily.c_str(), FontStyleRegular,
                  px, RectF(left, top + dateH, size.Width, px * 1.33f), color, L"clearline", clear);
    }
    return size;
}

SizeF ItemClock(Graphics* g, const std::wstring& shown, float px, PointF c, Color color, bool clear) {
    const size_t close = shown.find(L'}');
    return ClockArt(g, shown.substr(1, close - 1), shown.substr(close + 1), px, c, color, clear);
}

void StyledClock(Graphics& g, float pw, float ph) {
    const auto& s = clockkit::g_settings;
    const std::wstring& style = s.clockStyle;
    const float k = (float)(ph / g_dipH);
    std::wstring kind = L"clearline";
    float scale = 1.55f;
    if (style == L"glassCutout") kind = L"stencil", scale = 1.38f;
    else if (style == L"glassPinstripe") kind = L"rails", scale = 1.38f;
    else if (style == L"glassTower") kind = L"tall", scale = 2.05f / 2.6f;
    else if (style == L"flapGlass") kind = L"flip", scale = 1.0f;
    else if (style == L"flapClassic") kind = L"flipdark", scale = 1.0f;
    else if (style == L"neonHud") kind = L"neon", scale = 0.9f;
    else if (style == L"blockTerminal") kind = L"terminal", scale = 1.0f;
    else if (clockkit::IsStackedStyle(style)) kind = L"stacked", scale = 1.3f;
    const std::wstring time = ExpandClock(std::wstring(s.timeFormat == L"12h" ? L"{h}" : L"{HH}") +
                                          (s.showSeconds ? L":{mm}:{ss}" : L":{mm}"));
    const float px = std::fmax(6.0f, s.clockFontSize * scale * k);
    const SizeF size = ClockArt(nullptr, kind, time, px, PointF(), Color::White, false);
    PointF c(pw / 2, ph / 2 + s.verticalOffset * k);
    if (s.clockAlignment == L"topCenter") c.Y = (96 + s.verticalOffset) * k + size.Height / 2;
    else if (s.clockAlignment == L"left") c.X = 80 * k + size.Width / 2;
    else if (s.clockAlignment == L"right") c.X = pw - 80 * k - size.Width / 2;
    else if (s.clockAlignment == L"bottomLeft") {
        c.X = 80 * k + size.Width / 2;
        c.Y = ph - (80 + s.verticalOffset) * k - size.Height / 2;
    }
    g_glass = -1;
    ClockArt(&g, kind, time, px, c, Color(235, 255, 255, 255), false);
}

RectF ItemRect(Graphics& g, const Item& it) {
    SIZE p = PanelSize();
    float cx = (float)(it.x * p.cx), cy = (float)(it.y * p.cy), w, h;
    if (it.kind == kText && IsArtClock(it.text)) {
        g_linesPaint = it.lines;
        g_hiddenPaint = it.hidden;
        g_tunePaint = ParseTune(it.player);
        g_retroPaint = it.retro;
        const SizeF s = ItemClock(nullptr, ExpandClock(it.preview), (float)std::fmax(6.0, it.size * p.cy), PointF(),
                                  Color::White, false);
        w = s.Width;
        h = s.Height;
    } else if (IsText(it)) {
        FontFamily fam(it.font.empty() ? L"Segoe UI" : it.font.c_str());
        Font f(&fam, (float)std::fmax(6.0, it.size * p.cy), FontStyleRegular, UnitPixel);
        std::wstring t = it.preview.empty() ? L" " : PreviewText(it.preview);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        RectF box;
        float rw = (float)std::fmax(10.0, it.w * p.cx);
        g.MeasureString(t.c_str(), -1, &f, RectF(0, 0, it.w > 0 ? rw : 100000.0f, 100000.0f), &sf, &box);
        w = it.w > 0 ? rw : box.Width;
        h = std::fmax(8.0f, box.Height);
    } else {
        w = (float)std::fmax(10.0, it.w * p.cx);
        h = (float)std::fmax(10.0, it.h * p.cy);
    }
    return RectF(cx - w / 2, cy - h / 2, w, h);
}

void KeepInView() {
    if (!g_panel) return;
    SIZE p = PanelSize();
    if (p.cx <= 0 || p.cy <= 0) return;
    Graphics g(g_panel);
    for (auto& it : g_items) {
        RectF r = ItemRect(g, it);
        double a = it.rot * 3.14159265358979 / 180, c = fabs(cos(a)), sn = fabs(sin(a));
        double hx = (r.Width * c + r.Height * sn) / 2 / p.cx;
        double hy = (r.Width * sn + r.Height * c) / 2 / p.cy;
        if (g_free && it.kind != kElement) hx = hy = 0;  // the lock screen never lets Windows' parts leave the screen
        it.x = hx < 0.5 ? Clampd(it.x, hx, 1 - hx) : 0.5;
        it.y = hy < 0.5 ? Clampd(it.y, hy, 1 - hy) : 0.5;
    }
}

int Layer(const Item& it) { return it.kind == kElement ? 1 : it.behind ? 0 : 2; }

int ItemAt(int px, int py) {
    Graphics g(g_panel);
    for (int pass = 2; pass >= 0; pass--)
    for (int i = (int)g_items.size() - 1; i >= 0; i--) {
        if (Layer(g_items[i]) != pass) continue;
        if (g_items[i].kind == kElement && g_items[i].hide) continue;
        RectF r = ItemRect(g, g_items[i]);
        double qx = px, qy = py;
        if (g_items[i].rot != 0) {
            double a = -g_items[i].rot * 3.14159265358979 / 180;
            double cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2, dx = px - cx, dy = py - cy;
            qx = cx + dx * cos(a) - dy * sin(a);
            qy = cy + dx * sin(a) + dy * cos(a);
        }
        if (r.Contains((float)qx, (float)qy)) return i;
    }
    return -1;
}

bool FadedElementArt(Graphics& g, const Item& it, RectF r, float pw, float ph) {
    if (it.opacity >= 100) return ElementArt(g, it.match, r, false, ph);
    Bitmap layer(std::max(1, (int)pw), std::max(1, (int)ph), PixelFormat32bppPARGB);
    Graphics lg(&layer);
    lg.SetSmoothingMode(SmoothingModeAntiAlias);
    lg.SetTextRenderingHint(TextRenderingHintAntiAlias);
    if (!ElementArt(lg, it.match, r, false, ph)) return false;
    ColorMatrix fade = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                         {0, 0, 0, it.opacity / 100.0f, 0}, {0, 0, 0, 0, 1}}};
    ImageAttributes attrs;
    attrs.SetColorMatrix(&fade);
    g.DrawImage(&layer, RectF(0, 0, pw, ph), 0, 0, pw, ph, UnitPixel, &attrs);
    return true;
}

bool g_wallRead = false;
std::shared_ptr<Bitmap> g_wall;

void ReadWall(int w, int h) {
    if (g_wallRead && (!g_wall || ((int)g_wall->GetWidth() == w && (int)g_wall->GetHeight() == h))) return;
    g_wallRead = true;
    g_wall.reset();
    try {
        const auto source = winrt::Windows::System::UserProfile::LockScreen::GetImageStream();
        winrt::com_ptr<IStream> stream;
        if (!source || FAILED(CreateStreamOverRandomAccessStream(
                reinterpret_cast<::IUnknown*>(winrt::get_abi(source)), IID_PPV_ARGS(stream.put())))) return;
        Bitmap picture(stream.get());
        if (picture.GetLastStatus() != Ok || !picture.GetWidth() || !picture.GetHeight()) return;
        const REAL scale = std::max((REAL)w / picture.GetWidth(), (REAL)h / picture.GetHeight());
        const REAL dw = picture.GetWidth() * scale, dh = picture.GetHeight() * scale;
        auto scaled = std::make_shared<Bitmap>(w, h, PixelFormat32bppPARGB);
        Graphics g(scaled.get());
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        // Of a picture that is too tall, Windows cuts a third of the excess off the top and the rest off the bottom.
        if (g.DrawImage(&picture, RectF((w - dw) / 2, (h - dh) / 3, dw, dh)) == Ok) g_wall = scaled;
    } catch (winrt::hresult_error const& e) {
        DiagLog(L"Lock screen picture unavailable (0x%08X)", (uint32_t)e.code());
    }
}

float g_guideX = -1, g_guideY = -1;

// Moves a box (lo, len) so its edge or middle lands on the nearest line within reach.
float SnapAxis(float lo, float len, const std::vector<float>& lines, float reach, float& guide) {
    float best = reach, shift = 0;
    guide = -1;
    for (float line : lines) {
        for (int k = 0; k < 3; k++) {
            const float d = line - (lo + len * k / 2);
            if (std::fabs(d) < best) best = std::fabs(d), shift = d, guide = line;
        }
    }
    return shift;
}

// The box an item covers, rotation included.
RectF Bounds(Graphics& g, const Item& i) {
    const RectF r = ItemRect(g, i);
    const double a = i.rot * 3.14159265358979 / 180, c = fabs(cos(a)), s = fabs(sin(a));
    const float w = (float)(r.Width * c + r.Height * s), h = (float)(r.Width * s + r.Height * c);
    return RectF(r.X + (r.Width - w) / 2, r.Y + (r.Height - h) / 2, w, h);
}

// The screen's middle, edges and corner margin, then the same lines of every other item.
void SnapLines(Graphics& g, const Item& it, std::vector<float>& xs, std::vector<float>& ys) {
    const SIZE p = PanelSize();
    const float m = p.cy * 0.03f;
    // The screen comes first, so it wins a tie.
    xs = {p.cx / 2.0f, 0.0f, (float)p.cx, m, p.cx - m};
    ys = {p.cy / 2.0f, 0.0f, (float)p.cy, m, p.cy - m};
    for (auto& other : g_items) {
        if (&other == &it || (other.kind == kElement && other.hide)) continue;
        const RectF r = Bounds(g, other);
        xs.insert(xs.end(), {r.X + r.Width / 2, r.X, r.X + r.Width});
        ys.insert(ys.end(), {r.Y + r.Height / 2, r.Y, r.Y + r.Height});
    }
}

// Moves me off each box it overlaps, the shortest way that stays on screen.
// shortcut: a few passes only, so in a crowded corner some overlap can remain.
RectF PushOut(RectF me, const std::vector<RectF>& boxes, float w, float h, float& gx, float& gy) {
    for (int pass = 0; pass < 4; pass++) {
        bool hit = false;
        for (const RectF& o : boxes) {
            const float left = o.X - (me.X + me.Width), right = o.X + o.Width - me.X;
            const float up = o.Y - (me.Y + me.Height), down = o.Y + o.Height - me.Y;
            if (left > -0.5f || right < 0.5f || up > -0.5f || down < 0.5f) continue;
            float best = 1e9f, dx = 0, dy = 0;
            auto consider = [&](float x, float y) {
                const float d = std::fabs(x + y);
                if (d >= best || me.X + x < -0.5f || me.X + me.Width + x > w + 0.5f ||
                    me.Y + y < -0.5f || me.Y + me.Height + y > h + 0.5f) return;
                best = d, dx = x, dy = y;
            };
            consider(left, 0), consider(right, 0), consider(0, up), consider(0, down);
            if (dx != 0) gx = dx == left ? o.X : o.X + o.Width;
            if (dy != 0) gy = dy == up ? o.Y : o.Y + o.Height;
            me.X += dx, me.Y += dy;
            hit = hit || dx != 0 || dy != 0;
        }
        if (!hit) break;
    }
    return me;
}

// Shift+drag: snap to the lines above, then stop widgets from covering each other.
void SnapDrag(Item& it) {
    const SIZE p = PanelSize();
    Graphics g(g_panel);
    std::vector<float> xs, ys;
    SnapLines(g, it, xs, ys);
    RectF me = Bounds(g, it);
    const float sx = SnapAxis(me.X, me.Width, xs, (float)S(10), g_guideX);
    const float sy = SnapAxis(me.Y, me.Height, ys, (float)S(10), g_guideY);
    me.X += sx, me.Y += sy;
    float px = 0, py = 0;
    // Backgrounds (behind the clock, or half the screen or more) are meant to be covered.
    auto background = [&](const Item& i, const RectF& r) { return i.behind || r.Width * r.Height >= 0.5f * p.cx * p.cy; };
    if (!background(it, me)) {
        std::vector<RectF> boxes;
        for (auto& other : g_items) {
            if (&other == &it || (other.kind == kElement && other.hide)) continue;
            const RectF r = Bounds(g, other);
            if (!background(other, r)) boxes.push_back(r);
        }
        const RectF to = PushOut(me, boxes, (float)p.cx, (float)p.cy, g_guideX, g_guideY);
        px = to.X - me.X, py = to.Y - me.Y;
    }
    it.x = Clampd(it.x + (sx + px) / p.cx, 0, 1);
    it.y = Clampd(it.y + (sy + py) / p.cy, 0, 1);
}

const PCWSTR kStandIns[] = {L"Add widgets", L"@media", L"@status", L"@clock", L"@date", L"@pin"};

bool StandInListed(PCWSTR match) {
    const std::wstring key = Lower(match);
    if (ClockKitActive() && (key == L"@clock" || key == L"@date")) return true;
    for (auto& it : g_items) {
        if (it.kind != kElement) continue;
        const std::wstring m = Lower(it.match);
        if (m == key || (key == L"@status" && (m == L"@network" || m == L"@battery"))) return true;
    }
    return false;
}

void PaintPreview(Graphics& g) {
    KeepInView();
    SIZE p = PanelSize();
    float pw = (float)p.cx, ph = (float)p.cy;
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    if (g_drag || g_resizing) g.SetInterpolationMode(InterpolationModeBilinear);
    ReadWall(p.cx, p.cy);
    if (g_wall) {
        g.DrawImage(g_wall.get(), 0, 0, (INT)p.cx, (INT)p.cy);
    } else {
        LinearGradientBrush wall(RectF(0, 0, pw, ph), Color(255, 24, 28, 40), Color(255, 70, 44, 92),
                                 LinearGradientModeForwardDiagonal);
        g.FillRectangle(&wall, 0.0f, 0.0f, pw, ph);
    }

    // Stand-ins for what Windows itself draws. Clicking one turns it into a real, movable part.
    for (PCWSTR match : kStandIns) {
        if (StandInListed(match)) continue;
        const Item ghost = NewElement(match);
        ElementArt(g, ghost.match, ItemRect(g, ghost), false, ph);
    }

    bool clockDrawn = false;
    auto drawClock = [&]() {
        clockDrawn = true;
        if (ClockKitActive()) {
            StyledClock(g, pw, ph);
            return;
        }
    };

    for (int pass = 0; pass < 3; pass++) {
        for (int i = 0; i < (int)g_items.size(); i++) {
            Item& it = g_items[i];
            if (Layer(it) != pass) continue;
            if (pass >= 1 && !clockDrawn) drawClock();
            if (it.kind == kElement && it.hide) continue;
            RectF r = ItemRect(g, it);
            GraphicsState state = g.Save();
            if (it.rot != 0) {
                float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2;
                g.TranslateTransform(cx, cy);
                g.RotateTransform((float)it.rot);
                g.TranslateTransform(-cx, -cy);
            }
            if ((it.kind == kImage || it.kind == kVideo) && it.img) {
                float iw = (float)it.img->GetWidth(), ih = (float)it.img->GetHeight();
                float fx = r.Width / iw, fy = r.Height / ih;
                if (!it.stretch) fx = fy = std::fmin(fx, fy);
                ColorMatrix fade = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                     {0, 0, 0, it.opacity / 100.0f, 0}, {0, 0, 0, 0, 1}}};
                ImageAttributes attrs;
                attrs.SetColorMatrix(&fade);
                g.DrawImage(it.img.get(), RectF(r.X + (r.Width - iw * fx) / 2, r.Y + (r.Height - ih * fy) / 2, iw * fx, ih * fy),
                            0, 0, iw, ih, UnitPixel, &attrs);
            } else if (IsText(it)) {
                FontFamily fam(it.font.empty() ? L"Segoe UI" : it.font.c_str());
                Font f(&fam, (float)std::fmax(6.0, it.size * ph), FontStyleRegular, UnitPixel);
                StringFormat sf;
                sf.SetAlignment(StringAlignmentCenter);
                const bool clear = IsClear(it.color);
                int percent = it.opacity;
                if (it.kind == kText && IsArtClock(it.text)) {
                    const LookPart part = clear ? kBorder : kDigits;
                    percent = it.look[part] >= 0 ? it.look[part] : clockkit::g_settings.look.v[part];
                }
                const Color base = HexColor(it.color);
                const Color faded((BYTE)(base.GetA() * percent / 100), base.GetR(), base.GetG(), base.GetB());
                const std::wstring shownText = PreviewText(it.preview);
                if (it.kind == kText && IsArtClock(it.text)) {
                    g_glass = it.glass;
                    g_retroPaint = it.retro;
                    g_sharpPaint = it.sharp;
                    g_linesPaint = it.lines;
                    g_autoPaint = it.autoColor;
                    g_hiddenPaint = it.hidden;
                    g_tunePaint = ParseTune(it.player);
                    const PointF mid(r.X + r.Width / 2, r.Y + r.Height / 2);
                    const float em = (float)std::fmax(6.0, it.size * ph);
                    const bool player = it.text.rfind(L"{retro}", 0) == 0 || it.text.rfind(L"{lyrics}", 0) == 0 ||
                                        it.text.rfind(L"{spotify}", 0) == 0 || it.text.rfind(L"{viz}", 0) == 0;
                    if (player && it.opacity < 100) {
                        Bitmap layer(std::max(1, (int)pw), std::max(1, (int)ph), PixelFormat32bppPARGB);
                        Graphics lg(&layer);
                        lg.SetSmoothingMode(SmoothingModeAntiAlias);
                        lg.SetTextRenderingHint(TextRenderingHintAntiAlias);
                        ItemClock(&lg, ExpandClock(it.preview), em, mid, base, clear);
                        ColorMatrix fade = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                             {0, 0, 0, it.opacity / 100.0f, 0}, {0, 0, 0, 0, 1}}};
                        ImageAttributes attrs;
                        attrs.SetColorMatrix(&fade);
                        g.DrawImage(&layer, RectF(0, 0, pw, ph), 0, 0, pw, ph, UnitPixel, &attrs);
                    } else {
                        ItemClock(&g, ExpandClock(it.preview), em, mid, faded, clear);
                    }
                } else if (clear) {
                    GraphicsPath outline;
                    outline.AddString(shownText.c_str(), -1, &fam, FontStyleRegular,
                                      (float)std::fmax(6.0, it.size * ph), r, &sf);
                    Pen thin(faded, 0.75f);
                    g.DrawPath(&thin, &outline);
                } else {
                    SolidBrush br(faded);
                    g.DrawString(shownText.c_str(), -1, &f, r, &sf, &br);
                }
            } else if (it.kind == kVideo) {
                SolidBrush fill(Color((BYTE)(2 * it.opacity), 30, 30, 36)), tri(Color((BYTE)(220 * it.opacity / 100), 255, 255, 255));
                g.FillRectangle(&fill, r);
                float s = std::fmin(r.Width, r.Height) * 0.18f;
                Tri(g, tri, r.X + r.Width / 2 + s * 0.2f, r.Y + r.Height / 2, s * 1.6f, s, true);
                Str(g, it.file, RectF(r.X + 4, r.Y + 2, r.Width, (float)S(18)), (float)S(12), Color::White, FontStyleRegular, false);
            } else {
                const std::wstring part = Lower(it.match);
                bool shown = (ClockKitActive() && (part == L"@clock" || part == L"@date")) ||
                             (!it.hide && FadedElementArt(g, it, r, pw, ph));
                if (!shown) {
                    SolidBrush fill(Color(70, 80, 150, 255));
                    g.FillRectangle(&fill, r);
                    Str(g, (it.hide ? L"(hidden) " : L"") + it.match, RectF(r.X + 4, r.Y + 2, 1000, (float)S(18)), (float)S(12),
                        Color::White, FontStyleRegular, false);
                }
            }
            Pen pen(i == g_sel ? Color(255, 80, 200, 255) : Color(110, 255, 255, 255), i == g_sel ? 2.0f : 1.0f);
            if (i != g_sel) pen.SetDashStyle(DashStyleDash);
            g.DrawRectangle(&pen, r);
            if (i == g_sel && it.kind != kElement) {
                SolidBrush dot(Color(255, 80, 200, 255));
                const float side = (float)S(8);
                for (int c = 0; c < 4; c++) {
                    g.FillRectangle(&dot, (c & 1 ? r.X + r.Width : r.X) - side / 2,
                                    (c & 2 ? r.Y + r.Height : r.Y) - side / 2, side, side);
                }
            }
            g.Restore(state);
        }
    }
    if (!clockDrawn) drawClock();
    if (g_drag) {
        Pen guide(Color(230, 255, 90, 160), 1.0f);
        if (g_guideX >= 0) g.DrawLine(&guide, std::fmin(g_guideX, pw - 1), 0.0f, std::fmin(g_guideX, pw - 1), ph);
        if (g_guideY >= 0) g.DrawLine(&guide, 0.0f, std::fmin(g_guideY, ph - 1), pw, std::fmin(g_guideY, ph - 1));
    }
}


void RowText(Row& row, const std::wstring& s) { SetWindowTextW(row.val, s.c_str()); }
int Pos(Row& row) { return (int)SendMessageW(row.bar, TBM_GETPOS, 0, 0); }
void SetPos(Row& row, double v) { SendMessageW(row.bar, TBM_SETPOS, TRUE, std::lround(v)); }
void Check(HWND h, bool v) { SendMessageW(h, BM_SETCHECK, v ? BST_CHECKED : BST_UNCHECKED, 0); }
void Enable(int id, bool v) { EnableWindow(GetDlgItem(g_form, id), v); }

void UpdateHint() {
    Item* it = Sel();
    SetWindowTextW(g_title, it ? Label(*it).c_str() : L"Lock screen widgets");
    std::wstring s = L"Click a box to select it, drag to move it, wheel to resize. Press \"Add media\" to add an image or video.";
    if (it) {
        auto pc = [](double v) { return std::to_wstring(std::lround(v * 100)) + L"%"; };
        s = L"X " + pc(it->x) + L"  Y " + pc(it->y) + L"  Size " + pc(it->w) + L" x " + pc(it->h) + L"  Rot " +
            std::to_wstring(std::lround(it->rot)) + L" deg  |  drag = move, wheel = resize, Ctrl+wheel = rotate";
    }
    SetWindowTextW(g_hint, s.c_str());
}

struct Slide { HWND h; POINT from, to; };
std::vector<Slide> g_slides;
std::vector<HWND> g_shown;
ULONGLONG g_slideStart = 0;
int g_baseY = 0;
bool g_sliding = false;

POINT ControlPos(HWND h) {
    RECT r;
    GetWindowRect(h, &r);
    MapWindowPoints(nullptr, g_form, (POINT*)&r, 2);
    return {r.left, r.top};
}

void CALLBACK SlideTick(HWND form, UINT, UINT_PTR id, DWORD) {
    const double t = std::min(1.0, (GetTickCount64() - g_slideStart) / 260.0);
    const double ease = 1 - (1 - t) * (1 - t) * (1 - t);
    HDWP batch = BeginDeferWindowPos((int)g_slides.size());
    for (auto& s : g_slides) {
        if (!batch) break;
        const int x = s.from.x + (int)std::lround((s.to.x - s.from.x) * ease);
        const int y = s.from.y + (int)std::lround((s.to.y - s.from.y) * ease);
        batch = DeferWindowPos(batch, s.h, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);
    }
    if (batch) EndDeferWindowPos(batch);
    if (t >= 1) {
        g_sliding = false;
        RedrawWindow(form, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    } else {
        RedrawWindow(form, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        if (g_sliding) PostMessageW(form, kSlideMsg, 0, 0);
    }
}

void Reflow(bool animate) {
    if (!g_form || !g_baseY) return;
    std::vector<Slide> slides;
    std::vector<HWND> shown;
    bool moved = false;
    auto visible = [](HWND h) { return h && (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE); };
    auto put = [&](HWND h, int x, int y) {
        if (!visible(h)) return;
        const bool fresh = std::find(g_shown.begin(), g_shown.end(), h) == g_shown.end();
        shown.push_back(h);
        POINT from = ControlPos(h);
        if (fresh) from = {x, y + S(14)};
        if (from.x != x || from.y != y) moved = true;
        slides.push_back({h, from, {x, y}});
    };
    int line = g_baseY;
    for (Row* row : {&g_rW, &g_rH, &g_rT, &g_rRot, &g_rLen, &g_rTall, &g_rCT, &g_rCS}) {
        if (!visible(row->bar)) continue;
        put(row->name, S(26), line + S(6));
        put(row->bar, S(108), line);
        put(row->val, S(382), line + S(6));
        line += S(40);
    }

    int action = S(486);
    for (int id : {IdCenter, IdFill, IdRemove}) {
        HWND h = GetDlgItem(g_form, id);
        if (!visible(h)) continue;
        put(h, S(820), action);
        action += S(38);
    }

    int x = S(26);
    for (HWND h : {g_chkBehind, g_chkStretch, g_chkHide}) {
        if (!visible(h)) continue;
        put(h, x, S(304));
        x += S(180);
    }

    g_shown = shown;
    if (!moved) return;
    g_slides = slides;
    g_slideStart = animate ? GetTickCount64() : 0;
    SlideTick(g_form, 0, 77, 0);
    if (animate && !g_sliding) {
        g_sliding = true;
        PostMessageW(g_form, kSlideMsg, 0, 0);
    }
}

bool MotionOn() {
    BOOL on = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0);
    return on;
}

HWND g_veil = nullptr;
ULONGLONG g_veilStart = 0;

void EndVeil() {
    if (g_veil) DestroyWindow(g_veil);
    g_veil = nullptr;
}

void VeilStep() {
    const double t = (GetTickCount64() - g_veilStart) / 220.0;
    if (t >= 1 || !g_veil) {
        KillTimer(g_form, 4);
        EndVeil();
        return;
    }
    BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)std::lround(255 * (1 - t * t * (3 - 2 * t))), 0};
    UpdateLayeredWindow(g_veil, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &blend, ULW_ALPHA);
}

void StartVeil() {
    EndVeil();
    if (!MotionOn() || IsIconic(g_form)) return;
    RECT c;
    GetClientRect(g_form, &c);
    SIZE size{c.right, c.bottom};
    POINT origin{0, 0}, zero{0, 0};
    ClientToScreen(g_form, &origin);
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, size.cx, size.cy);
    HGDIOBJ old = SelectObject(mem, bitmap);
    if (PrintWindow(g_form, mem, PW_CLIENTONLY | 2)) {
        g_veil = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                 L"STATIC", L"", WS_POPUP, origin.x, origin.y, size.cx, size.cy, g_form, nullptr,
                                 nullptr, nullptr);
    }
    if (g_veil) {
        HRGN area = CreateRectRgn(0, S(48), S(452), S(398));
        HRGN column = CreateRectRgn(S(808), S(444), size.cx, size.cy);
        CombineRgn(area, area, column, RGN_OR);
        DeleteObject(column);
        SetWindowRgn(g_veil, area, FALSE);
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, 0};
        UpdateLayeredWindow(g_veil, screen, &origin, &size, mem, &zero, 0, &blend, ULW_ALPHA);
        ShowWindow(g_veil, SW_SHOWNOACTIVATE);
        g_veilStart = GetTickCount64();
        SetTimer(g_form, 4, 15, nullptr);
    }
    SelectObject(mem, old);
    DeleteObject(bitmap);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

void SyncControls() {
    Item* it = Sel();
    const bool has = it, text = it && IsText(*it), el = it && it->kind == kElement;
    const bool media = has && !text && !el;
    const bool widget = it && it->kind == kText &&
                        (it->text.rfind(L"{retro}", 0) == 0 || it->text.rfind(L"{lyrics}", 0) == 0 ||
                         it->text.rfind(L"{spotify}", 0) == 0 || it->text.rfind(L"{viz}", 0) == 0 ||
                         it->text.rfind(L"{xaml}", 0) == 0);
    const bool artClock = it && it->kind == kText && IsArtClock(it->text) && !widget;
    const std::wstring part = el ? Lower(it->match) : L"";
    const bool windowsClock = part == L"@clock" || part == L"@date";
    bool listed = false;
    for (auto& e : g_items) {
        if (e.kind == kElement && (Lower(e.match) == L"@clock" || Lower(e.match) == L"@date")) listed = true;
    }
    const bool clockSliders = windowsClock || (!has && !listed);
    const bool freeze = !g_drag && !g_resizing && IsWindowVisible(g_form);
    static std::wstring shownFor;
    const std::wstring now = it ? std::to_wstring(g_sel) + L"|" + std::to_wstring(it->kind) + it->match + it->text + it->file : L"";
    if (freeze && now != shownFor) StartVeil();
    shownFor = now;
    if (freeze) SendMessageW(g_form, WM_SETREDRAW, FALSE, 0);
    auto show = [](HWND h, bool visible) { ShowWindow(h, visible ? SW_SHOWNA : SW_HIDE); };
    auto row = [&](Row& r, bool visible) {
        show(r.name, visible);
        show(r.bar, visible);
        show(r.val, visible);
    };
    auto button = [&](int id, bool visible) {
        show(GetDlgItem(g_form, id), visible);
        Enable(id, visible);
    };
    const bool isViz = widget && it->text.rfind(L"{viz}", 0) == 0;
    const viz::Look look = isViz ? viz::Parse(it->retro) : viz::Look();
    row(g_rW, has && !el && !isViz);
    row(g_rLen, isViz && look.style != 4);
    row(g_rTall, isViz && look.style != 4);
    SetPos(g_rLen, look.length);
    SetPos(g_rTall, look.tall);
    RowText(g_rLen, std::to_wstring(look.length) + L"%");
    RowText(g_rTall, std::to_wstring(look.tall) + L"%");
    row(g_rH, media);
    row(g_rT, text);
    row(g_rRot, has && !el);
    row(g_rCT, clockSliders);
    row(g_rCS, clockSliders);
    show(g_chkStretch, media);
    show(g_chkBehind, has && !el);
    show(g_chkHide, el);
    button(IdFill, media);
    button(IdEditText, has && it->kind == kText && !widget);
    button(IdColor, text && !widget);
    button(IdThisClock, artClock);
    button(IdThisWidget, widget);
    Enable(IdOpacity, has);
    button(IdRemove, has);
    button(IdCenter, has);
    button(IdUp, has);
    button(IdDown, has);
    if (it) {
        SetPos(g_rW, Clampd(it->w * 100, 5, 100));
        SetPos(g_rH, Clampd(it->h * 100, 5, 100));
        SetPos(g_rT, Clampd(it->size * 1000, 5, 150));
        SetPos(g_rRot, Clampd(it->rot, -180, 180));
        Check(g_chkStretch, it->stretch);
        Check(g_chkBehind, it->behind);
        Check(g_chkHide, it->hide);
    }
    RowText(g_rW, std::to_wstring(Pos(g_rW)) + L"%");
    RowText(g_rH, std::to_wstring(Pos(g_rH)) + L"%");
    RowText(g_rT, std::to_wstring(Pos(g_rT) / 10) + L"." + std::to_wstring(Pos(g_rT) % 10) + L"%");
    RowText(g_rRot, std::to_wstring(Pos(g_rRot)) + L" deg");
    UpdateHint();
    Reflow(false);
    if (freeze) {
        SendMessageW(g_form, WM_SETREDRAW, TRUE, 0);
        RedrawWindow(g_form, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
}

void RefreshList() {
    g_tags.clear();
    SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    for (auto& it : g_items) SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)Label(it).c_str());
    if (g_sel >= (int)g_items.size()) g_sel = (int)g_items.size() - 1;
    SendMessageW(g_list, LB_SETCURSEL, g_sel, 0);
}

void Changed() {
    RefreshList();
    SyncControls();
    Repaint();
    AutoSave();
}

void Select(int i) {
    g_sel = i;
    SendMessageW(g_list, LB_SETCURSEL, i, 0);
    SyncControls();
    Repaint();
}


HINSTANCE Instance();

HWND Ctl(HWND parent, PCWSTR cls, PCWSTR text, DWORD style, int x, int y, int w, int h, int id = 0, DWORD ex = 0) {
    HWND c = CreateWindowExW(ex, cls, text, WS_CHILD | WS_VISIBLE | style, S(x), S(y), S(w), S(h), parent,
                             (HMENU)(INT_PTR)id, Instance(), nullptr);
    SendMessageW(c, WM_SETFONT, (WPARAM)g_font, TRUE);
    return c;
}
HWND Btn(HWND p, PCWSTR t, int x, int y, int w, int h, int id) {
    return Ctl(p, L"BUTTON", t, WS_TABSTOP | BS_PUSHBUTTON, x, y, w, h, id);
}

HINSTANCE Instance() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (PCWSTR)&Instance, &m);
    return m;
}

const WCHAR kFormClass[] = L"CLSW_Editor";
const WCHAR kPanelClass[] = L"CLSW_Preview";
const WCHAR kDlgClass[] = L"CLSW_Dialog";
const WCHAR kTrayClass[] = L"CLSW_Tray";

int g_dlgResult = 0;

void LevelText(HWND bar) {
    const int part = GetDlgCtrlID(bar) - IdLevel;
    const int pos = (int)SendMessageW(bar, TBM_GETPOS, 0, 0);
    std::wstring s = std::to_wstring(pos) + L"%";
    if (pos < 0) s = L"Global";
    else if (part == kThickness) {
        s = pos ? std::to_wstring(pos / 10) + L"." + std::to_wstring(pos % 10) + L" px" : L"Auto";
    }
    SetWindowTextW((HWND)GetWindowLongPtrW(bar, GWLP_USERDATA), s.c_str());
}

void PreviewTune(HWND d) {
    Item* it = Sel();
    if (!it) return;
    PlayerTune tune = ParseTune(it->player);
    for (int i = 0; i < PlayerTune::kCount; i++) {
        HWND bar = GetDlgItem(d, IdTune + i);
        if (!bar) continue;
        tune.v[i] = (int)SendMessageW(bar, TBM_GETPOS, 0, 0);
        SetWindowTextW((HWND)GetWindowLongPtrW(bar, GWLP_USERDATA), (std::to_wstring(tune.v[i]) + L"%").c_str());
    }
    if (HWND modern = GetDlgItem(d, IdModern)) tune.style = SendMessageW(modern, BM_GETCHECK, 0, 0) == BST_CHECKED;
    it->player = TuneText(tune);
    Repaint();
}

LRESULT CALLBACK DlgProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_COMMAND && (LOWORD(w) == IDOK || LOWORD(w) == IDCANCEL)) { g_dlgResult = LOWORD(w); return 0; }
    if (m == WM_COMMAND && LOWORD(w) == IdOpacityAll) { g_dlgResult = IdOpacityAll; return 0; }
    if (m == WM_COMMAND && LOWORD(w) == IdReset) {
        if (HWND modern = GetDlgItem(h, IdModern); modern || GetDlgItem(h, IdTune + 2)) {
            for (int i = 0; i < PlayerTune::kCount; i++) {
                if (HWND bar = GetDlgItem(h, IdTune + i)) SendMessageW(bar, TBM_SETPOS, TRUE, 100);
            }
            if (modern) Check(modern, true);
            PreviewTune(h);
            return 0;
        }
        for (int part = 0; part <= kLookCount; part++) {
            HWND bar = GetDlgItem(h, IdLevel + part);
            if (!bar) continue;
            const bool inherits = SendMessageW(bar, TBM_GETRANGEMIN, 0, 0) < 0;
            SendMessageW(bar, TBM_SETPOS, TRUE, inherits ? -1 : part == kThickness ? 0 : 100);
            LevelText(bar);
        }
        return 0;
    }
    if ((m == WM_HSCROLL && l && GetDlgCtrlID((HWND)l) >= IdTune && GetDlgCtrlID((HWND)l) < IdTune + PlayerTune::kCount) ||
        (m == WM_COMMAND && LOWORD(w) == IdModern)) {
        PreviewTune(h);
        return 0;
    }
    if (m == WM_HSCROLL && l) { LevelText((HWND)l); return 0; }
    if (m == WM_CLOSE) { g_dlgResult = IDCANCEL; return 0; }
    if (m == WM_NOTIFY && ((NMHDR*)l)->idFrom == IdChoices && ((NMHDR*)l)->code == NM_DBLCLK) {
        if (ListView_GetNextItem(((NMHDR*)l)->hwndFrom, -1, LVNI_SELECTED) >= 0) g_dlgResult = IDOK;
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

HWND OpenDialog(PCWSTR title, int cw, int ch) {
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    RECT rc = {0, 0, S(cw), S(ch)}, o;
    AdjustWindowRectEx(&rc, style, FALSE, WS_EX_DLGMODALFRAME);
    GetWindowRect(g_form, &o);
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    g_dlgResult = 0;
    return CreateWindowExW(WS_EX_DLGMODALFRAME, kDlgClass, title, style, (o.left + o.right - w) / 2,
                           (o.top + o.bottom - h) / 2, w, h, g_form, nullptr, Instance(), nullptr);
}

void RunDialog(HWND d, HWND focus) {
    EnableWindow(g_form, FALSE);
    ShowWindow(d, SW_SHOW);
    SetFocus(focus);
    MSG msg;
    while (!g_dlgResult) {
        BOOL r = GetMessageW(&msg, nullptr, 0, 0);
        if (r <= 0) { if (!r) PostQuitMessage((int)msg.wParam); g_dlgResult = IDCANCEL; break; }
        if (!IsDialogMessageW(d, &msg)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    EnableWindow(g_form, TRUE);
}

bool TextDialog(PCWSTR title, std::wstring& value,
                PCWSTR label = L"Text to show on the lock screen (Enter makes a new line):") {
    HWND d = OpenDialog(title, 420, 240);
    Ctl(d, L"STATIC", label, 0, 12, 10, 396, 20);
    std::wstring init;
    for (wchar_t c : value) {
        if (c == L'\n') init += L"\r\n";
        else if (c != L'\r') init += c;
    }
    HWND e = Ctl(d, L"EDIT", init.c_str(), WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_WANTRETURN | ES_AUTOVSCROLL,
                 12, 34, 396, 150, IdCustom, WS_EX_CLIENTEDGE);
    Btn(d, L"OK", 220, 198, 90, 30, IDOK);
    Btn(d, L"Cancel", 318, 198, 90, 30, IDCANCEL);
    RunDialog(d, e);
    bool ok = g_dlgResult == IDOK;
    if (ok) value = WindowString(e);
    DestroyWindow(d);
    return ok && !Trim(value).empty();
}

std::wstring ElementDialog() {
    HWND d = OpenDialog(L"Hide or move a lock screen part", 420, 440);
    Ctl(d, L"STATIC", L"Pick a lock screen part (double-click to add), or type a custom element name / on-screen text below:",
        0, 12, 10, 396, 40);
    HWND lv = Ctl(d, WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_NOCOLUMNHEADER | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                  12, 54, 396, 280, IdChoices, WS_EX_CLIENTEDGE);
    ListView_SetExtendedListViewStyle(lv, LVS_EX_FULLROWSELECT);
    ListView_SetBkColor(lv, RGB(30, 34, 48));
    ListView_SetTextBkColor(lv, RGB(30, 34, 48));
    ListView_SetTextColor(lv, RGB(255, 255, 255));
    HIMAGELIST il = ImageList_Create(S(28), S(28), ILC_COLOR32, 8, 0);
    for (auto& c : kChoices) {
        Bitmap bmp(S(28), S(28), PixelFormat32bppARGB);
        {
            Graphics g(&bmp);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            g.Clear(Color(255, 38, 44, 66));
            ElementArt(g, c.match, RectF((float)S(3), (float)S(3), (float)S(22), (float)S(22)), true, 100);
        }
        HBITMAP hb = nullptr;
        bmp.GetHBITMAP(Color(0, 0, 0), &hb);
        ImageList_Add(il, hb, nullptr);
        DeleteObject(hb);
    }
    ListView_SetImageList(lv, il, LVSIL_SMALL);
    LVCOLUMNW col{};
    col.mask = LVCF_WIDTH;
    col.cx = S(370);
    SendMessageW(lv, LVM_INSERTCOLUMNW, 0, (LPARAM)&col);
    for (int i = 0; i < (int)ARRAYSIZE(kChoices); i++) {
        LVITEMW item{};
        item.mask = LVIF_TEXT | LVIF_IMAGE;
        item.iItem = i;
        item.iImage = i;
        item.pszText = (PWSTR)kChoices[i].name;
        SendMessageW(lv, LVM_INSERTITEMW, 0, (LPARAM)&item);
    }
    Ctl(d, L"STATIC", L"Custom:", 0, 12, 348, 60, 20);
    HWND txt = Ctl(d, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 76, 345, 332, 24, IdCustom, WS_EX_CLIENTEDGE);
    Btn(d, L"Add", 220, 394, 90, 30, IDOK);
    Btn(d, L"Cancel", 318, 394, 90, 30, IDCANCEL);
    RunDialog(d, lv);
    std::wstring result;
    if (g_dlgResult == IDOK) {
        result = Trim(WindowString(txt));
        int i = ListView_GetNextItem(lv, -1, LVNI_SELECTED);
        if (result.empty() && i >= 0) result = kChoices[i].match;
    }
    DestroyWindow(d);
    return result;
}

// Empty when the file fits; the limits match what the preview and lock screen will load.
std::wstring TooLarge(const std::wstring& path, Kind kind) {
    const ULONGLONG limit = kind == kImage ? 64ull << 20 : kind == kVideo ? 256ull << 20 : 64ull << 10;
    WIN32_FILE_ATTRIBUTE_DATA info{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &info)) return L"";  // the copy or read reports it
    const ULONGLONG size = ((ULONGLONG)info.nFileSizeHigh << 32) | info.nFileSizeLow;
    if (size <= limit) return L"";
    auto text = [](ULONGLONG n) {
        return n >= 1ull << 20 ? std::to_wstring((n + (1 << 20) - 1) >> 20) + L" MB"
                               : std::to_wstring((n + 1023) >> 10) + L" KB";
    };
    return path.substr(path.find_last_of(L"\\/") + 1) + L" is too large to preview (" + text(size) +
           L", the limit is " + text(limit) + L"), so it was not added.";
}

void ShowTooLarge(const std::wstring& why) {
    Status(why);
    MessageBoxW(g_form, why.c_str(), L"File too large", MB_OK | MB_ICONERROR);
}

void AddMedia() {
    std::vector<WCHAR> buf(32768, L'\0');
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_form;
    ofn.lpstrTitle = L"Pick one or more images, videos or text files";
    ofn.lpstrFilter = L"Images and videos\0*.png;*.jpg;*.jpeg;*.gif;*.bmp;*.mp4;*.m4v;*.mov;*.wmv;*.avi;*.webm\0"
                      L"Text files\0*.txt\0All files\0*.*\0";
    ofn.lpstrFile = buf.data();
    ofn.nMaxFile = (DWORD)buf.size();
    WCHAR profile[MAX_PATH] = L"";
    GetEnvironmentVariableW(L"USERPROFILE", profile, MAX_PATH);
    std::wstring downloads = std::wstring(profile) + L"\\Downloads";
    ofn.lpstrInitialDir = downloads.c_str();
    ofn.Flags = OFN_EXPLORER | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn)) return;

    std::vector<std::wstring> files;
    std::wstring first = buf.data();
    PCWSTR p = buf.data() + first.size() + 1;
    if (!*p) files.push_back(first);
    for (; *p; p += wcslen(p) + 1) files.push_back(first + L"\\" + p);

    EnsureContentDir();
    std::wstring rejected;
    for (auto& src : files) {
        std::wstring name = src.substr(src.find_last_of(L'\\') + 1);
        const std::wstring why = TooLarge(src, KindFromFile(name));
        if (!why.empty()) {
            rejected += why + L"\n";
            continue;
        }
        std::wstring dest = ContentDir() + name;
        if (_wcsicmp(src.c_str(), dest.c_str())) {
            Status(L"Copying " + name + L" ...");
            UpdateWindow(g_status);
            const bool existed = PathFileExistsW(dest.c_str()) != FALSE;
            if (!CopyFileW(src.c_str(), dest.c_str(), FALSE)) {
                Status(L"Could not copy the file (error " + std::to_wstring(GetLastError()) + L").");
                continue;
            }
            if (!existed) RememberCopy(name);
        }
        Item it = NewItem(KindFromFile(name), name, L"");
        double off = ((int)(g_items.size() % 5) - 2) * 0.06;
        it.x = it.y = Clampd(0.5 + off, 0, 1);
        double nh = GetDlgItemInt(g_form, IdNumH, nullptr, FALSE);
        double aspect = nh > 0 ? GetDlgItemInt(g_form, IdNumW, nullptr, FALSE) / nh : 16.0 / 9;
        if (it.kind == kImage && it.img) {
            it.h = Clampd(it.w * ((double)it.img->GetHeight() / it.img->GetWidth()) * aspect, 0.05, 1);
        } else if (it.kind == kVideo) {
            it.h = Clampd(it.w * (9.0 / 16.0) * aspect, 0.05, 1);
        }
        g_items.push_back(it);
        g_sel = (int)g_items.size() - 1;
        Changed();
    }
    if (!rejected.empty()) ShowTooLarge(rejected);
}


void Move(HWND h, int x, int y, int w, int ht) { MoveWindow(h, x, y, w, ht, TRUE); }
RECT WorkArea() {
    MONITORINFO mi{sizeof(mi)};
    POINT zero{0, 0};
    GetMonitorInfoW(MonitorFromPoint(zero, MONITOR_DEFAULTTOPRIMARY), &mi);
    return mi.rcWork;
}

void ApplyLayout() {
    double nw = GetDlgItemInt(g_form, IdNumW, nullptr, FALSE), nh = GetDlgItemInt(g_form, IdNumH, nullptr, FALSE);
    if (nw < 320 || nh < 200) return;
    const int screen = (int)SendMessageW(g_cmb, CB_GETCURSEL, 0, 0);
    const double scale = screen >= 0 && screen < (int)g_scales.size() ? g_scales[screen] : g_screenDpi;
    g_dipW = nw / scale;
    g_dipH = nh / scale;
    RefreshParts();
    double aspect = nh / nw;
    int pw = S(616), ph = (int)(pw * aspect);
    if (ph > S(338)) { ph = S(338); pw = (int)(ph / aspect); }
    Move(g_panel, S(460) + (S(616) - pw) / 2, S(52) + (S(338) - ph) / 2, pw, ph);
    SetWindowRgn(g_panel, CreateRoundRectRgn(0, 0, pw + 1, ph + 1, S(14), S(14)), TRUE);

    RECT work = WorkArea(), rc = {0, 0, S(1100), S(680)};
    AdjustWindowRectEx(&rc, (DWORD)GetWindowLongPtrW(g_form, GWL_STYLE), FALSE, 0);
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    SetWindowPos(g_form, nullptr, std::max((int)work.left, (int)work.right - w - S(12)),
                 std::max((int)work.top, (int)work.bottom - h - S(12)), w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    g_baseY = S(134);
    Reflow(false);
    Repaint();
    InvalidateRect(g_form, nullptr, TRUE);
}

void UseScreen(int i) {
    if (i < 0 || i >= (int)g_screens.size()) return;
    g_loading = true;
    SetDlgItemInt(g_form, IdNumW, g_screens[i].right - g_screens[i].left, FALSE);
    SetDlgItemInt(g_form, IdNumH, g_screens[i].bottom - g_screens[i].top, FALSE);
    g_loading = false;
    ApplyLayout();
}

BOOL CALLBACK MonitorProc(HMONITOR m, HDC, LPRECT, LPARAM) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(m, &mi)) return TRUE;
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    RECT r = mi.rcMonitor;
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
        r = {0, 0, (LONG)dm.dmPelsWidth, (LONG)dm.dmPelsHeight};
    }
    g_screens.push_back(r);
    UINT dpi = 0, dpiY = 0;
    g_scales.push_back(SUCCEEDED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dpi, &dpiY)) && dpi ? dpi / 96.0 : g_screenDpi);
    bool main = mi.dwFlags & MONITORINFOF_PRIMARY;
    std::wstring s = L"Display " + std::to_wstring(g_screens.size()) + L": " + std::to_wstring(r.right - r.left) +
                     L" x " + std::to_wstring(r.bottom - r.top) + (main ? L" (main)" : L"");
    int i = (int)SendMessageW(g_cmb, CB_ADDSTRING, 0, (LPARAM)s.c_str());
    if (main) SendMessageW(g_cmb, CB_SETCURSEL, i, 0);
    return TRUE;
}

Row Slider(PCWSTR text, int labelX, int labelW, int barX, int barW, int lo, int hi, int value) {
    Row r;
    r.name = Ctl(g_form, L"STATIC", text, 0, labelX, 0, labelW, 20);
    r.bar = Ctl(g_form, TRACKBAR_CLASSW, L"", WS_TABSTOP | TBS_AUTOTICKS, barX, 0, barW, 36);
    SendMessageW(r.bar, TBM_SETRANGEMIN, FALSE, lo);
    SendMessageW(r.bar, TBM_SETRANGEMAX, FALSE, hi);
    SendMessageW(r.bar, TBM_SETTICFREQ, std::max(1, (hi - lo) / 20), 0);
    SendMessageW(r.bar, TBM_SETPOS, TRUE, value);
    r.val = Ctl(g_form, L"STATIC", L"", 0, barX + barW + 4, 0, 50, 20);
    return r;
}

HWND Number(int x, int id, int lo) {
    HWND e = Ctl(g_form, L"EDIT", L"", WS_TABSTOP | ES_NUMBER, x, 12, 75, 24, id, WS_EX_CLIENTEDGE);
    HWND up = Ctl(g_form, UPDOWN_CLASSW, L"", UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_NOTHOUSANDS, 0, 0, 0, 0);
    SendMessageW(up, UDM_SETBUDDY, (WPARAM)e, 0);
    SendMessageW(up, UDM_SETRANGE32, lo, 15360);
    return e;
}

void ShowClockSliders() {
    SetPos(g_rCT, std::lround(g_clockTop * 100));
    SetPos(g_rCS, std::lround(g_clockSize * 100));
    RowText(g_rCT, std::to_wstring(Pos(g_rCT)) + L"%");
    RowText(g_rCS, std::to_wstring(Pos(g_rCS)) + L"%");
}

// True if the lock screen has measured its parts again since the last call.
bool LoadLockParts() {
    WCHAR local[MAX_PATH] = L"";
    GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    const std::wstring path =
        std::wstring(local) + L"\\Packages\\Microsoft.LockApp_cw5n1h2txyewy\\LocalState" + kPartsFile;
    FILETIME written{};
    if (!GetFileWriteTime(path, written) || !FileTimeChanged(written, g_partsRead)) return false;
    g_partsRead = written;
    if (!ReadLockParts(path, g_parts)) return false;
    if (const auto clock = g_parts.boxes.find(L"@clock"); clock != g_parts.boxes.end()) {
        if (clock->second[4]) g_clockSize = clock->second[4] / kPresetH;
        g_clockTop = clock->second[1] / kPresetH - 0.62 * g_clockSize;
    }
    return true;
}

void StepHistory(int dir) {
    if (g_drag || g_resizing) return;
    if (dir < 0 ? g_histPos == 0 : g_histPos + 1 >= g_history.size()) return;
    g_histPos += dir;
    const Snapshot& snap = g_history[g_histPos];
    g_items = snap.items;
    g_sel = snap.sel;
    g_clockTop = snap.clockTop;
    g_clockSize = snap.clockSize;
    ShowClockSliders();
    RefreshParts();
    SaveClock();
    Changed();
    UpdateUndoButtons();
}

void CreateControls() {
    g_loading = true;
    auto text = [](PCWSTR t, int x, int y, int w, int h) { return Ctl(g_form, L"STATIC", t, 0, x, y, w, h); };
    auto btn = [](PCWSTR t, int x, int y, int w, int id, int h = 30) { Btn(g_form, t, x, y, w, h, id); };
    static HFONT big = CreateFontW(-S(24), 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    static HFONT head = CreateFontW(-S(14), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    auto font = [](HWND h, HFONT f) { SendMessageW(h, WM_SETFONT, (WPARAM)f, TRUE); };
    DWORD chk = WS_TABSTOP | BS_AUTOCHECKBOX;

    btn(L"Clock settings", 230, 7, 120, IdClockSettings);
    btn(L"Opacity", 362, 7, 100, IdOpacity);
    btn(L"Single widget", 474, 7, 120, IdRevert);
    btn(L"Close", 606, 7, 90, IdClose);
    btn(L"\u21B6", 830, 7, 40, IdUndo);
    btn(L"\u21B7", 876, 7, 40, IdRedo);
    g_chkAuto = Ctl(g_form, L"BUTTON", L"Auto save", chk, 960, 9, 120, 26, IdAuto);
    Check(g_chkAuto, true);

    g_title = Ctl(g_form, L"STATIC", L"", SS_ENDELLIPSIS | SS_NOPREFIX, 26, 56, 420, 34);
    font(g_title, big);
    g_hint = text(L"", 26, 92, 420, 36);
    g_panel = Ctl(g_form, kPanelClass, L"", 0, 460, 52, 616, 338);
    g_rW = Slider(L"Width", 26, 80, 108, 270, 5, 100, 25);
    g_rH = Slider(L"Height", 26, 80, 108, 270, 5, 100, 25);
    g_rT = Slider(L"Text size", 26, 80, 108, 270, 5, 150, 35);
    g_rRot = Slider(L"Rotation", 26, 80, 108, 270, -180, 180, 0);
    g_rLen = Slider(L"Length", 26, 80, 108, 270, 25, 400, 100);
    g_rTall = Slider(L"Width (tall)", 26, 80, 108, 270, 25, 300, 100);
    g_rCT = Slider(L"Clock top", 26, 80, 108, 270, 0, 60, (int)std::lround(g_clockTop * 100));
    g_rCS = Slider(L"Clock size", 26, 80, 108, 270, 0, 30, (int)std::lround(g_clockSize * 100));
    RowText(g_rCT, std::to_wstring(Pos(g_rCT)) + L"%");
    RowText(g_rCS, std::to_wstring(Pos(g_rCS)) + L"%");
    g_chkStretch = Ctl(g_form, L"BUTTON", L"Stretch to fit", chk, 26, 300, 150, 22, IdStretch);
    g_chkBehind = Ctl(g_form, L"BUTTON", L"Behind the clock", chk, 26, 300, 170, 22, IdBehind);
    g_chkHide = Ctl(g_form, L"BUTTON", L"Hide element", chk, 26, 300, 170, 22, IdHide);
    btn(L"Edit text...", 26, 342, 100, IdEditText, 36);
    btn(L"Text color...", 132, 342, 100, IdColor, 36);
    btn(L"This clock", 238, 342, 100, IdThisClock, 36);
    btn(L"This widget", 238, 342, 100, IdThisWidget, 36);
    btn(L"+ Add media", 344, 342, 100, IdAddMedia, 36);

    font(text(L"Screen", 26, 418, 160, 22), head);
    g_cmb = Ctl(g_form, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, 26, 456, 214, 200, IdScreen);
    g_lblSize = text(L"Size", 26, 496, 34, 20);
    g_numW = Number(62, IdNumW, 320);
    g_lblX = text(L"x", 142, 496, 12, 20);
    g_numH = Number(158, IdNumH, 200);
    for (HWND h : {g_numW, g_numH, GetWindow(g_numW, GW_HWNDNEXT), GetWindow(g_numH, GW_HWNDNEXT)}) {
        RECT r;
        GetWindowRect(h, &r);
        MapWindowPoints(nullptr, g_form, (POINT*)&r, 2);
        SetWindowPos(h, nullptr, r.left, S(492), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }
    g_lblNote = text(L"in pixels, as in Windows", 26, 522, 214, 20);
    g_chkFree = Ctl(g_form, L"BUTTON", L"Allow parts off screen", chk, 26, 546, 214, 22, IdFree);
    Check(g_chkFree, g_free);
    g_status = Ctl(g_form, L"STATIC", L"Not saved yet.", SS_NOPREFIX, 26, 570, 214, 52);
    btn(L"Save now", 26, 624, 120, IdSave, 32);

    font(text(L"Layers (last = in front)", 268, 454, 240, 22), head);
    g_list = Ctl(g_form, L"LISTBOX", L"", WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS,
                 268, 482, 244, 130, IdList);
    SendMessageW(g_list, LB_SETITEMHEIGHT, 0, S(24));
    SetWindowRgn(g_list, CreateRoundRectRgn(0, 0, S(244) + 1, S(130) + 1, S(12), S(12)), TRUE);
    btn(L"Send backward", 268, 620, 118, IdUp);
    btn(L"Bring forward", 394, 620, 118, IdDown);

    font(text(L"Add", 544, 454, 240, 22), head);
    btn(L"Text...", 544, 486, 118, IdAddText);
    btn(L"Clock", 670, 486, 118, IdAddClock);
    btn(L"Widgets", 544, 524, 118, IdAddWidget);
    btn(L"Visualizer", 670, 524, 118, IdAddViz);
    btn(L"Hide / move lock screen part...", 544, 562, 244, IdAddElement);
    btn(L"Add ALL lock screen parts", 544, 600, 244, IdAddAll);

    font(text(L"Actions", 820, 454, 240, 22), head);
    btn(L"Center", 820, 486, 244, IdCenter);
    btn(L"Fill screen (stretch)", 820, 524, 244, IdFill);
    btn(L"Remove", 820, 562, 244, IdRemove);
    btn(L"Import...", 820, 620, 118, IdImport);
    btn(L"Export...", 946, 620, 118, IdExport);

    for (int id : {IdUndo, IdRedo}) {
        static HFONT arrows = CreateFontW(-S(18), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                                          CLEARTYPE_QUALITY, 0, L"Segoe UI Symbol");
        font(GetDlgItem(g_form, id), arrows);
    }

    g_screens.clear();
    g_scales.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonitorProc, 0);
    g_loading = false;
    UseScreen((int)SendMessageW(g_cmb, CB_GETCURSEL, 0, 0));
}

struct ClockPart { PCWSTR text, font; double y, w, size; };
struct ClockStyle { PCWSTR name; double x; ClockPart parts[2]; };
const ClockStyle kClocks[] = {
    {L"Big", 0.5, {{L"{HH}:{mm}", L"Segoe UI Semibold", 0.3, 0.5, 0.14}}},
    {L"Bottom left with date", 0.2, {{L"{dddd}, {d} {MMMM}", L"Segoe UI", 0.66, 0.3, 0.03},
                                     {L"{HH}:{mm}", L"Segoe UI Semibold", 0.78, 0.35, 0.13}}},
    {L"Stacked Signal", 0.5, {{L"{HH}\n{mm}", L"Bahnschrift", 0.42, 0.25, 0.15}}},
    {L"Stacked Duet", 0.5, {{L"{HH}", L"Segoe UI Semibold", 0.32, 0.25, 0.15},
                                              {L"{mm}", L"Segoe UI Light", 0.52, 0.25, 0.15}}},
    {L"Stacked Poster", 0.5, {{L"{HH}\n{mm}", L"Impact", 0.42, 0.25, 0.15}}},
    {L"Glass Cutout", 0.5, {{L"{stencil}{HH}:{mm}", L"Segoe UI", 0.35, 0.5, 0.14}}},
    {L"Glass Pinstripe", 0.5, {{L"{rails}{HH}:{mm}", L"Segoe UI", 0.35, 0.5, 0.14}}},
    {L"Glass Tower", 0.5, {{L"{tall}{HH}:{mm}", L"Segoe UI", 0.35, 0.5, 0.14}}},
    {L"Flap Glass", 0.5, {{L"{flip}{HH}:{mm}", L"Segoe UI", 0.45, 0.5, 0.14}}},
    {L"Flap Classic", 0.5, {{L"{flipdark}{h}:{mm}", L"Segoe UI", 0.45, 0.5, 0.14}}},
    {L"Neon HUD", 0.5, {{L"{neon}{HH}:{mm}:{ss}", L"Segoe UI", 0.45, 0.5, 0.12}}},
    {L"Clearline", 0.5, {{L"{clearline}{HH}:{mm}", L"Segoe UI", 0.45, 0.5, 0.14}}},
    {L"Block Terminal", 0.5, {{L"{terminal}{HH}:{mm}", L"Segoe UI", 0.45, 0.5, 0.14}}},
};


#define CLOCK_COLORS L"default=Theme default|white=White|black=Black|red=Red|orange=Orange|yellow=Yellow|silver=Silver|cyan=Cyan|blue=Blue|green=Green|amber=Amber|coral=Coral|magenta=Magenta|violet=Violet"
#define CLOCK_FONTS L"default=Theme default|Segoe UI Variable Display=Segoe UI Variable|Segoe UI Light=Segoe UI Light|Bahnschrift=Bahnschrift|Impact=Impact|Consolas=Consolas|Calibri Light=Calibri Light|Georgia=Georgia|Trebuchet MS=Trebuchet MS"
#define CLOCK_COLOR_NAMES L"default|white|red|orange|yellow|amber|coral|magenta|violet|blue|cyan|green|silver|black|#8B0000|#FFF8E7"
#define CLOCK_ONOFF L"1=On|0=Off"
#define CLOCK_GLASS_COLORS CLOCK_COLORS L"|clear=Clear"

struct ClockOption { PCWSTR key, label, choices, hint; };
const ClockOption kClockOptions[] = {
    {L"clockStyle", L"Clock style", L"defaultOnly=Windows default|glassCutout=Glass Cutout|glassPinstripe=Glass Pinstripe|glassTower=Glass Tower|stacked=Stacked|blockTerminal=Block Terminal|flapGlass=Flap Glass|flapClassic=Flap Classic|clearline=Clearline|neonHud=Neon HUD", nullptr},
    {L"timeFormat", L"Time format", L"auto=Automatic|24h=24-hour|12h=12-hour", nullptr},
    {L"showSeconds", L"Seconds", L"auto=Automatic|on=Show|off=Hide", nullptr},
    {L"clockFontSize", L"Clock size (0, 20-300)", nullptr, L"0|80|100|140|165|200|240"},
    {L"clockAlignment", L"Position", L"auto=Automatic|topCenter=Top center|center=Center|bottomLeft=Bottom left|left=Left|right=Right", nullptr},
    {L"verticalOffset", L"Vertical offset (-200-400)", nullptr, L"-100|-50|0|50|100|200"},
    {L"showDateCapsule", L"Date", CLOCK_ONOFF, nullptr},
    {L"showBatteryStatus", L"Battery", CLOCK_ONOFF, nullptr},
    {L"hudSettings.colorPreset", L"HUD: colors", L"default=Dark Red & Ivory|matrix=Matrix Green|crimson=Crimson & Amber|violet=Violet & Cyan", nullptr},
    {L"hudSettings.frameColor", L"HUD: frame", nullptr, CLOCK_COLOR_NAMES},
    {L"hudSettings.digitColor", L"HUD: digits", nullptr, CLOCK_COLOR_NAMES},
    {L"hudSettings.accentColor", L"HUD: accent", nullptr, CLOCK_COLOR_NAMES},
    {L"hudSettings.secondsColor", L"HUD: seconds", nullptr, CLOCK_COLOR_NAMES},
    {L"hudSettings.glowColor", L"HUD: glow", nullptr, CLOCK_COLOR_NAMES},
    {L"hudSettings.showHeaderBar", L"HUD: header bar", CLOCK_ONOFF, nullptr},
    {L"hudSettings.chassisOpacity", L"HUD: opacity (0-255)", nullptr, L"0|80|130|170|220|255"},
    {L"terminalSettings.colorPreset", L"Terminal: colors", L"amber=Amber|green=Green|cyan=Cyan|white=White", nullptr},
    {L"terminalSettings.showPromptBar", L"Terminal: prompt", CLOCK_ONOFF, nullptr},
    {L"terminalSettings.showGlow", L"Terminal: glow", CLOCK_ONOFF, nullptr},
    {L"terminalSettings.cardOpacity", L"Terminal: card (0-255)", nullptr, L"0|100|165|220|255"},
    {L"flapSettings.glassOpacity", L"Flap: glass (0-255)", nullptr, L"0|45|90|150|255"},
    {L"flapSettings.cornerRadius", L"Flap: corners (-1-48)", nullptr, L"-1|0|8|16|32|48"},
    {L"flapSettings.showSplitSeam", L"Flap: split seam", CLOCK_ONOFF, nullptr},
    {L"flapSettings.digitColor", L"Flap: digit color", CLOCK_COLORS, nullptr},
    {L"clearlineSettings.fontWeight", L"Glass: font weight", L"default=Theme default|thin=Thin|light=Light|normal=Regular|semibold=SemiBold|bold=Bold", nullptr},
    {L"clearlineSettings.textColor", L"Glass: text color", CLOCK_GLASS_COLORS, nullptr},
    {L"clearlineSettings.fontFamily", L"Glass: font", CLOCK_FONTS, nullptr},
    {L"clearlineSettings.showShadow", L"Glass: shadow", CLOCK_ONOFF, nullptr},
    {L"clearlineSettings.liquidGlass", L"Glass: intensity (-1-200)", nullptr, L"-1|0|60|85|100|140|170|200"},
    {L"clearlineSettings.verticalStretch", L"Tower: stretch (100-240)", nullptr, L"100|140|175|210|240"},
    {L"stackedSettings.variant", L"Stacked: variant", L"bahnschrift=Signal|segoe=Duet|impact=Poster", nullptr},
    {L"stackedSettings.rowSpacing", L"Stacked: spacing (-60-120)", nullptr, L"-30|0|30|60|120"},
    {L"stackedSettings.minuteOpacity", L"Stacked: minutes % (0)", nullptr, L"0|40|60|80|100"},
    {L"stackedSettings.textColor", L"Stacked: color", CLOCK_GLASS_COLORS, nullptr},
    {L"stackedSettings.fontFamily", L"Stacked: font", CLOCK_FONTS, nullptr},
    {L"stackedSettings.showShadow", L"Stacked: shadow", CLOCK_ONOFF, nullptr},
    {L"stackedSettings.liquidGlass", L"Stacked: glass (0-200)", nullptr, L"0|60|85|100|140|170|200"},
};

std::vector<std::wstring> SplitBar(PCWSTR list) {
    std::vector<std::wstring> out(1);
    for (; *list; ++list) {
        if (*list == L'|') out.emplace_back();
        else out.back() += *list;
    }
    return out;
}

unsigned LookParts(const std::wstring& text) {
    auto bit = [](int part) { return 1u << part; };
    auto is = [&](PCWSTR tag) { return text.rfind(tag, 0) == 0; };
    if (is(L"{retro}") || is(L"{lyrics}") || is(L"{spotify}") || is(L"{viz}") || is(L"{xaml}")) return bit(kLookCount);
    const unsigned glass = bit(kTint) | bit(kBorder) | bit(kEdge) | bit(kFrost) | bit(kShadow) |
                           bit(kThickness) | bit(kDigits);
    if (is(L"{clearline}")) return glass | bit(kDate);
    if (is(L"{stencil}") || is(L"{rails}") || is(L"{tall}")) return glass;
    if (is(L"{neon}")) return bit(kDigits) | bit(kCard) | bit(kGlow) | bit(kDate) | bit(kOther);
    if (is(L"{terminal}")) return bit(kDigits) | bit(kCard) | bit(kGlow) | bit(kDate);
    return bit(kDigits) | bit(kCard);
}

void OpacityDialog(bool global) {
    Item* it = global ? nullptr : Sel();
    if (!global && !it) return;
    const bool art = it && it->kind == kText && IsArtClock(it->text);
    unsigned parts = global ? (1u << kLookCount) - 1 : art ? LookParts(it->text) : 1u << kLookCount;
    if (art && IsClear(it->color)) parts &= ~((1u << kTint) | (1u << kFrost) | (1u << kShadow));
    const auto saved = clockkit::ReadClockOverrides();
    const Look shared = clockkit::GlobalLook(saved);

    int rows = 0;
    for (int part = 0; part <= kLookCount; part++) rows += (parts >> part) & 1;

    HWND d = OpenDialog(global ? L"Glass and opacity: all clocks" : art ? L"Opacity: this clock" : L"Opacity",
                        440, 56 + rows * 34);
    std::vector<HWND> bars;
    int y = 12;
    for (int part = 0; part <= kLookCount; part++) {
        if (!((parts >> part) & 1)) continue;
        const bool whole = part == kLookCount;
        const int lo = art ? -1 : 0, hi = whole ? 100 : LookMax(part);
        const int value = whole ? it->opacity : global ? shared.v[part] : it->look[part];
        Ctl(d, L"STATIC", whole ? L"Opacity" : kLookFields[part].label, 0, 12, y + 6, 150, 20);
        HWND bar = Ctl(d, TRACKBAR_CLASSW, L"", WS_TABSTOP, 166, y, 200, 32, IdLevel + part);
        HWND text = Ctl(d, L"STATIC", L"", 0, 372, y + 6, 60, 20);
        SendMessageW(bar, TBM_SETRANGEMIN, FALSE, lo);
        SendMessageW(bar, TBM_SETRANGEMAX, FALSE, hi);
        SendMessageW(bar, TBM_SETPOS, TRUE, value);
        SetWindowLongPtrW(bar, GWLP_USERDATA, (LONG_PTR)text);
        LevelText(bar);
        bars.push_back(bar);
        y += 34;
    }
    Btn(d, L"Reset", 12, y + 8, 90, 30, IdReset);
    Btn(d, L"Apply", 238, y + 8, 90, 30, IDOK);
    Btn(d, L"Cancel", 336, y + 8, 90, 30, IDCANCEL);
    RunDialog(d, bars[0]);

    it = global ? nullptr : Sel();
    const bool apply = g_dlgResult == IDOK && (global || it);
    std::wstring out;
    if (apply && global) {
        for (auto& [key, value] : saved) {
            if (key.rfind(L"look.", 0) != 0) out += key + L"=" + value + L"\r\n";
        }
    }
    if (apply) {
        const Look defaults;
        for (HWND bar : bars) {
            const int part = GetDlgCtrlID(bar) - IdLevel;
            const int pos = (int)SendMessageW(bar, TBM_GETPOS, 0, 0);
            if (part == kLookCount) it->opacity = pos;
            else if (!global) it->look[part] = pos;
            else if (pos != defaults.v[part]) {
                out += std::wstring(L"look.") + kLookFields[part].key + L"=" + std::to_wstring(pos) + L"\r\n";
            }
        }
    }
    DestroyWindow(d);
    if (!apply) return;
    if (!global) {
        Changed();
        return;
    }
    EnsureContentDir();
    const std::wstring path = ContentDir() + L"clock-settings.txt";
    if (WriteUtf8(path, out)) {
        GrantRead(path);
        clockkit::LoadSettings();
        Repaint();
        Status(L"Opacity settings saved. They apply the next time the lock screen refreshes.");
    } else {
        Status(L"Could not save the opacity settings.");
    }
}

void VisualizerMenu();
void TextColorMenu(int hit);

void WidgetDialog() {
    Item* it = Sel();
    if (!it || it->kind != kText) return;
    if (it->text.rfind(L"{viz}", 0) == 0) {
        VisualizerMenu();
        return;
    }
    if (it->text.rfind(L"{xaml}", 0) == 0) {
        TextColorMenu(g_sel);
        return;
    }
    const bool lyrics = it->text.rfind(L"{lyrics}", 0) == 0;
    const bool retroPlayer = it->text.rfind(L"{retro}", 0) == 0;
    if (!lyrics && !retroPlayer && it->text.rfind(L"{spotify}", 0) != 0) return;
    const std::wstring before = it->player;
    const PlayerTune tune = ParseTune(before);
    const std::vector<int> rows = retroPlayer ? std::vector<int>{1, 2, 4} : std::vector<int>{0, 1, 2, 3, 4};

    HWND d = OpenDialog(L"This widget", 440, 90 + (int)rows.size() * 34);
    int y = 12;
    for (int i : rows) {
        Ctl(d, L"STATIC", kTuneNames[i], 0, 12, y + 6, 150, 20);
        HWND bar = Ctl(d, TRACKBAR_CLASSW, L"", WS_TABSTOP, 166, y, 200, 32, IdTune + i);
        HWND text = Ctl(d, L"STATIC", L"", 0, 372, y + 6, 60, 20);
        SendMessageW(bar, TBM_SETRANGEMIN, FALSE, kTuneMin[i]);
        SendMessageW(bar, TBM_SETRANGEMAX, FALSE, retroPlayer && i == 1 ? 100 : kTuneMax[i]);
        SendMessageW(bar, TBM_SETPOS, TRUE, tune.v[i]);
        SetWindowLongPtrW(bar, GWLP_USERDATA, (LONG_PTR)text);
        SetWindowTextW(text, (std::to_wstring(tune.v[i]) + L"%").c_str());
        y += 34;
    }
    if (lyrics) {
        Check(Ctl(d, L"BUTTON", L"Modern controls", WS_TABSTOP | BS_AUTOCHECKBOX, 12, y + 4, 200, 24, IdModern), tune.style);
    }
    y += 34;
    Btn(d, L"Reset", 12, y, 90, 30, IdReset);
    Btn(d, L"Apply", 238, y, 90, 30, IDOK);
    Btn(d, L"Cancel", 336, y, 90, 30, IDCANCEL);
    RunDialog(d, GetDlgItem(d, IdTune + rows[0]));

    const bool apply = g_dlgResult == IDOK;
    DestroyWindow(d);
    it = Sel();
    if (!it) return;
    if (apply) {
        Changed();
    } else {
        it->player = before;
        Repaint();
    }
}

void ClockSettingsDialog() {
    constexpr int kCount = (int)ARRAYSIZE(kClockOptions), kRows = (kCount + 1) / 2;
    const PCWSTR kUnset = L"(from Windhawk)";
    const auto saved = clockkit::ReadClockOverrides();

    HWND d = OpenDialog(L"Clock settings", 740, 90 + kRows * 28);
    Ctl(d, L"STATIC", L"\"(from Windhawk)\" keeps the value from the mod's Settings tab.", 0, 12, 10, 700, 20);
    std::vector<HWND> boxes;
    for (int i = 0; i < kCount; i++) {
        const ClockOption& option = kClockOptions[i];
        const int x = i < kRows ? 12 : 376, y = 38 + (i % kRows) * 28;
        Ctl(d, L"STATIC", option.label, 0, x, y + 4, 168, 20);
        HWND box = Ctl(d, L"COMBOBOX", L"",
                       WS_TABSTOP | WS_VSCROLL | (option.choices ? CBS_DROPDOWNLIST : CBS_DROPDOWN),
                       x + 172, y, 180, 240, IdCustom);
        boxes.push_back(box);

        std::wstring current;
        bool set = false;
        for (auto& [key, value] : saved) {
            if (key == option.key) current = value, set = true;
        }

        SendMessageW(box, CB_ADDSTRING, 0, (LPARAM)kUnset);
        int selected = 0, index = 1;
        for (auto& entry : SplitBar(option.choices ? option.choices : option.hint)) {
            const size_t eq = entry.find(L'=');
            const std::wstring label = eq == std::wstring::npos ? entry : entry.substr(eq + 1);
            SendMessageW(box, CB_ADDSTRING, 0, (LPARAM)label.c_str());
            if (set && option.choices && entry.substr(0, eq) == current) selected = index;
            index++;
        }
        if (option.choices || !set) SendMessageW(box, CB_SETCURSEL, selected, 0);
        else SetWindowTextW(box, current.c_str());
    }
    Btn(d, L"Glass and opacity", 12, 48 + kRows * 28, 160, 30, IdOpacityAll);
    Btn(d, L"Apply", 540, 48 + kRows * 28, 90, 30, IDOK);
    Btn(d, L"Cancel", 638, 48 + kRows * 28, 90, 30, IDCANCEL);
    RunDialog(d, boxes[0]);

    const bool openOpacity = g_dlgResult == IdOpacityAll;
    if (g_dlgResult == IDOK || openOpacity) {
        std::wstring out;
        for (int i = 0; i < kCount; i++) {
            const ClockOption& option = kClockOptions[i];
            std::wstring value;
            if (option.choices) {
                const int selected = (int)SendMessageW(boxes[i], CB_GETCURSEL, 0, 0);
                if (selected > 0) {
                    const std::wstring entry = SplitBar(option.choices)[selected - 1];
                    value = entry.substr(0, entry.find(L'='));
                }
            } else {
                value = Trim(WindowString(boxes[i]));
                if (wcsstr(option.key, L"Color")) {
                    wu::Color parsed{};
                    if (value != L"default" && !clockkit::ResolveColorSetting(value, parsed)) value.clear();
                } else {
                    wchar_t* end = nullptr;
                    if (!value.empty()) wcstol(value.c_str(), &end, 10);
                    if (!end || *end) value.clear();
                }
            }
            if (!value.empty()) out += std::wstring(option.key) + L"=" + value + L"\r\n";
        }
        for (auto& [key, value] : saved) {
            if (key.rfind(L"look.", 0) == 0) out += key + L"=" + value + L"\r\n";
        }
        const std::wstring path = ContentDir() + L"clock-settings.txt";
        if (WriteUtf8(path, out)) {
            GrantRead(path);
            clockkit::LoadSettings();
            Status(L"Clock settings saved. They apply the next time the lock screen refreshes.");
        } else {
            Status(L"Could not save the clock settings.");
        }
    }
    DestroyWindow(d);
    if (openOpacity) OpacityDialog(true);
}

void ThisClockDialog() {
    Item* it = Sel();
    if (!it || it->kind != kText || !IsArtClock(it->text)) return;
    bool canGlass = false;
    for (PCWSTR tag : {L"{stencil}", L"{rails}", L"{tall}", L"{clearline}"}) {
        if (it->text.rfind(tag, 0) == 0) canGlass = true;
    }

    HWND d = OpenDialog(L"This clock", 380, 150);
    const DWORD combo = WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWN;
    Ctl(d, L"STATIC", L"Color (name or #RRGGBB)", 0, 12, 18, 168, 20);
    HWND color = Ctl(d, L"COMBOBOX", L"", combo, 184, 14, 180, 240, IdCustom);
    for (auto& entry : SplitBar(CLOCK_COLOR_NAMES)) SendMessageW(color, CB_ADDSTRING, 0, (LPARAM)entry.c_str());
    if (canGlass) SendMessageW(color, CB_ADDSTRING, 0, (LPARAM)L"clear");
    SetWindowTextW(color, HasOwnColor(it->color, it->colorSet) ? it->color.c_str() : L"default");
    Ctl(d, L"STATIC", L"Glass (-1 = global, 0-200)", 0, 12, 56, 168, 20);
    HWND glass = Ctl(d, L"COMBOBOX", L"", combo, 184, 52, 180, 240, IdCustom);
    for (auto& entry : SplitBar(L"-1|0|60|85|100|140|170|200")) SendMessageW(glass, CB_ADDSTRING, 0, (LPARAM)entry.c_str());
    SetWindowTextW(glass, std::to_wstring(it->glass).c_str());
    EnableWindow(glass, canGlass);
    Btn(d, L"Apply", 178, 104, 90, 30, IDOK);
    Btn(d, L"Cancel", 274, 104, 90, 30, IDCANCEL);
    RunDialog(d, color);

    it = Sel();
    const bool apply = g_dlgResult == IDOK && it;
    if (apply) {
        const std::wstring chosen = Trim(WindowString(color));
        wu::Color parsed{};
        if (!_wcsicmp(chosen.c_str(), L"default")) {
            it->color = L"#FFFFFFFF";
            it->colorSet = false;
        } else if (canGlass && IsClear(chosen)) {
            it->color = L"clear";
            it->colorSet = true;
        } else if (clockkit::ResolveColorSetting(chosen, parsed)) {
            WCHAR hex[16];
            wsprintfW(hex, L"#%02X%02X%02X%02X", parsed.A, parsed.R, parsed.G, parsed.B);
            it->color = hex;
            it->colorSet = true;
        }
        const std::wstring level = Trim(WindowString(glass));
        wchar_t* end = nullptr;
        const long n = wcstol(level.c_str(), &end, 10);
        if (canGlass && !level.empty() && !*end) it->glass = (int)std::clamp(n, -1L, 200L);
    }
    DestroyWindow(d);
    if (apply) Changed();
}

void AddClock() {
    HMENU menu = CreatePopupMenu();
    for (int i = 0; i < (int)ARRAYSIZE(kClocks); i++) AppendMenuW(menu, MF_STRING, i + 1, kClocks[i].name);
    POINT pt;
    GetCursorPos(&pt);
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (!cmd) return;
    const ClockStyle& style = kClocks[cmd - 1];
    for (auto& part : style.parts) {
        if (!part.text) continue;
        Item n = NewItem(kText, L"", part.text);
        n.font = part.font;
        n.x = style.x;
        n.y = part.y;
        n.w = part.w;
        n.size = part.size;
        g_items.push_back(n);
    }
    g_sel = (int)g_items.size() - 1;
    Changed();
}

void FreeSpot(Item& n) {
    for (int tries = 1; tries <= 24; tries++) {
        bool taken = false;
        for (const Item& it : g_items) {
            if (it.kind != kElement && std::fabs(it.x - n.x) < 0.04 && std::fabs(it.y - n.y) < 0.09) taken = true;
        }
        if (!taken) return;
        n.y = 0.15 + 0.23 * (tries % 4);
        n.x = 0.5 + ((tries / 4) % 2 ? -0.32 : 0.32) * (tries >= 4) + 0.03 * (tries / 8);
    }
}

bool PickLayoutZip(WCHAR (&path)[MAX_PATH], bool save) {
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_form;
    ofn.lpstrFilter = L"Widget layouts (*.zip)\0*.zip\0";
    ofn.lpstrDefExt = L"zip";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_NOCHANGEDIR | (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    return save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn);
}

std::wstring FolderName(std::wstring name, const std::wstring& fallback) {
    for (auto& c : name) if (c < 32 || wcschr(L"<>:\"/\\|?*{}", c)) c = L'_';
    name = Trim(name.substr(0, 80));
    while (!name.empty() && (name.back() == L'.' || name.back() == L' ')) name.pop_back();
    return name.empty() ? fallback : name;
}

std::wstring NameLine(const std::wstring& text) {
    for (auto line : Lines(text)) {
        line = Trim(line);
        line = Trim(line.substr(std::min(line.find_first_not_of(L"/#"), line.size())));
        if (Lower(line.substr(0, 5)) == L"name=") return Trim(line.substr(5));
    }
    return L"";
}

std::wstring Stem(const std::wstring& path) {
    const std::wstring leaf = path.substr(path.find_last_of(L"\\/") + 1);
    return leaf.substr(0, leaf.find_last_of(L'.'));
}

bool RunTar(const std::wstring& arguments) {
    WCHAR system[MAX_PATH] = L"";
    GetSystemDirectoryW(system, MAX_PATH);
    const std::wstring exe = std::wstring(system) + L"\\tar.exe";
    std::wstring line = L"\"" + exe + L"\" " + arguments;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        return false;
    }
    DWORD code = 1;
    if (WaitForSingleObject(pi.hProcess, 180000) == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &code);
    else TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return code == 0;
}

void DeleteTree(const std::wstring& folder) {
    std::wstring from = folder + L'\0';
    SHFILEOPSTRUCTW op{};
    op.wFunc = FO_DELETE;
    op.pFrom = from.c_str();
    op.fFlags = FOF_NO_UI;
    SHFileOperationW(&op);
}

bool PlainName(const std::wstring& name) {
    return !name.empty() && name != L"." && name != L".." && name.find_first_of(L"\\/:") == std::wstring::npos;
}

std::wstring ScriptPath(const std::wstring& widget) {
    WCHAR buf[MAX_PATH] = L"";
    GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH);
    const std::wstring dir = std::wstring(buf) + L"\\LockWidgetScripts";
    CreateDirectoryW(dir.c_str(), nullptr);
    std::wstring flat = widget;
    std::replace(flat.begin(), flat.end(), L'/', L'_');
    return dir + L"\\" + flat + L".ps1";
}

std::vector<std::pair<std::wstring, HANDLE>> g_scripts;

void StopScript(const std::wstring& widget) {
    for (size_t i = g_scripts.size(); i-- > 0;) {
        if (_wcsicmp(g_scripts[i].first.c_str(), widget.c_str())) continue;
        CloseHandle(g_scripts[i].second);
        g_scripts.erase(g_scripts.begin() + i);
    }
}

void StopScripts() {
    for (auto& script : g_scripts) CloseHandle(script.second);
    g_scripts.clear();
}

HANDLE StartScript(const std::wstring& script) {
    WCHAR system[MAX_PATH] = L"";
    GetSystemDirectoryW(system, MAX_PATH);
    const std::wstring exe = std::wstring(system) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
    std::wstring args = L"\"" + exe + L"\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + script + L"\"";
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    if (!job) return nullptr;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof(limits)) ||
        !CreateProcessW(exe.c_str(), args.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | CREATE_SUSPENDED,
                        nullptr, nullptr, &si, &pi)) {
        CloseHandle(job);
        return nullptr;
    }
    if (AssignProcessToJobObject(job, pi.hProcess)) {
        ResumeThread(pi.hThread);
    } else {
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(job);
        job = nullptr;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return job;
}

void SyncScripts() {
    static std::vector<std::wstring> wanted;
    static FILETIME read{};
    static std::wstring readFrom;
    const std::wstring file = CfgFile();
    FILETIME written{};
    if (!GetFileWriteTime(file, written) || FileTimeChanged(written, read) || file != readFrom) {
        wanted.clear();
        std::wstring err, config = ReadTextFileUtf8(file, err);
        for (auto& e : ReadEntries(config)) {
            for (auto& kv : e) {
                if (kv.first != L"text" || kv.second.rfind(L"{xaml}", 0) != 0) continue;
                const std::wstring name = kv.second.substr(6);
                if (custom::IsWid(name) && custom::SafeName(name)) wanted.push_back(name);
            }
        }
        read = err.empty() ? written : FILETIME{};
        readFrom = file;
    }
    auto same = [](const std::wstring& a, const std::wstring& b) { return !_wcsicmp(a.c_str(), b.c_str()); };
    for (size_t i = g_scripts.size(); i-- > 0;) {
        bool keep = false;
        for (auto& name : wanted) keep = keep || same(name, g_scripts[i].first);
        if (!keep) StopScript(std::wstring(g_scripts[i].first));
    }
    for (auto& name : wanted) {
        bool running = false;
        for (auto& script : g_scripts) running = running || same(name, script.first);
        const std::wstring path = ScriptPath(name);
        if (running || !PathFileExistsW(path.c_str())) continue;
        if (HANDLE job = StartScript(path)) g_scripts.push_back({name, job});
    }
}

void CALLBACK ScriptTick(HWND, UINT, UINT_PTR, DWORD) { SyncScripts(); }

void OpenInNotepad(const std::wstring& file) {
    ShellExecuteW(nullptr, L"open", L"notepad.exe", (L"\"" + file + L"\"").c_str(), nullptr, SW_SHOWNORMAL);
}

HRESULT CALLBACK ReviewClicked(HWND, UINT message, WPARAM button, LPARAM, LONG_PTR file) {
    if (message != TDN_BUTTON_CLICKED || button != 100) return S_OK;
    OpenInNotepad(*(const std::wstring*)file);
    return S_FALSE;
}

bool g_importing = false;

bool AskToRun(const std::wstring& name, const std::wstring& review) {
    const std::wstring warning = !g_importing ? L"" :
        L"WARNING: this custom widget came from an imported layout. Only allow it if you trust whoever sent "
        L"the zip. Files that came with it can be used by the code and are not shown here.\n\n";
    const std::wstring text = warning + name + L" contains PowerShell code.\n\n"
        L"It will run as you, with access to your files, for as long as the widget is added. "
        L"Only allow code you understand or trust.\n\nAllow it to run?";
    auto show = (decltype(&TaskDialogIndirect))GetProcAddress(LoadLibraryW(L"comctl32.dll"), "TaskDialogIndirect");
    const TASKDIALOG_BUTTON buttons[] = {{100, L"Open in Notepad"}, {IDYES, L"Yes"}, {IDNO, L"No"}};
    TASKDIALOGCONFIG ask{sizeof(ask)};
    ask.hwndParent = g_form;
    ask.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_SIZE_TO_CONTENT;
    ask.pszWindowTitle = L"Widget code";
    ask.pszMainIcon = TD_WARNING_ICON;
    ask.pszContent = text.c_str();
    ask.pButtons = buttons;
    ask.cButtons = ARRAYSIZE(buttons);
    ask.nDefaultButton = IDNO;
    ask.pfCallback = ReviewClicked;
    ask.lpCallbackData = (LONG_PTR)&review;
    int answer = IDNO;
    if (show && SUCCEEDED(show(&ask, &answer, nullptr, nullptr))) return answer == IDYES;
    OpenInNotepad(review);
    return MessageBoxW(g_form, text.c_str(), L"Widget code", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
}

int ScriptSeconds(const std::wstring& info) {
    const size_t at = info.find(L"interval=");
    return at == std::wstring::npos ? 5 : std::clamp(_wtoi(info.c_str() + at + 9), 1, 3600);
}

bool ApproveScript(const std::wstring& name, const std::wstring& code, int seconds) {
    StopScript(name);
    DeleteFileW(ScriptPath(name).c_str());
    if (Trim(code).empty()) return true;
    const std::wstring review = ScriptPath(name) + L".review.txt";
    if (!WriteUtf8(review, L"\xFEFF" + code)) return false;
    if (!AskToRun(name, review)) return false;
    auto quote = [](const std::wstring& path) {
        std::wstring out;
        for (wchar_t c : path) out += c == L'\'' ? L"''" : std::wstring(1, c);
        return out;
    };
    const std::wstring script = L"\xFEFF$ProgressPreference = 'SilentlyContinue'\r\n"
        L"$data = '" + quote(ContentDir() + custom::DataName(name)) + L"'\r\n"
        L"$settings = '" + quote(ContentDir() + custom::SettingsName(name)) + L"'\r\nwhile ($true) {\r\n"
        L"  try { $out = & {\r\n" + code + L"\r\n  } | Out-String; [IO.File]::WriteAllText($data, $out) }\r\n"
        L"  catch { [IO.File]::WriteAllText($data, \"error=$_\") }\r\n"
        L"  Start-Sleep -Seconds " + std::to_wstring(seconds) + L"\r\n}\r\n";
    return WriteUtf8(ScriptPath(name), script);
}

bool IsDataFile(const std::wstring& name) {
    return name.size() >= 9 && !_wcsicmp(name.c_str() + name.size() - 9, L".data.txt");
}

void CopyTree(const std::wstring& from, const std::wstring& to, bool grant) {
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((from + L"\\*").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) return;
    CreateDirectoryW(to.c_str(), nullptr);
    do {
        const std::wstring name = fd.cFileName;
        if (name == L"." || name == L".." || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && IsDataFile(name)) continue;
        const std::wstring source = from + L"\\" + name, target = to + L"\\" + name;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) CopyTree(source, target, grant);
        else if (CopyFileW(source.c_str(), target.c_str(), TRUE) && grant) GrantRead(target);
    } while (FindNextFileW(find, &fd));
    FindClose(find);
}

void CopyImages(const std::wstring& widgetPath, const std::wstring& from, const std::wstring& to, bool grant) {
    std::wstring error;
    const std::wstring text = ReadTextFileUtf8(widgetPath, error);
    for (PCWSTR open : {L"Tag=\"file:", L"Tag='file:"}) {
        const wchar_t quote = open[4];
        for (size_t at = text.find(open); at != std::wstring::npos; at = text.find(open, at + 1)) {
            const size_t start = at + wcslen(open), end = text.find(quote, start);
            if (end == std::wstring::npos) break;
            const std::wstring file = text.substr(start, end - start);
            if (!PlainName(file) || !PathFileExistsW((from + file).c_str())) continue;
            CreateDirectoryW(to.substr(0, to.size() - 1).c_str(), nullptr);
            if (CopyFileW((from + file).c_str(), (to + file).c_str(), FALSE) && grant) GrantRead(to + file);
        }
    }
}

bool InstallCustomWidget(const std::wstring& folder, const std::wstring& name, bool& allowed, std::wstring& installed) {
    EnsureContentDir();
    const std::wstring why = TooLarge(folder + name, kTextFile);
    if (!why.empty()) {
        ShowTooLarge(why);
        return false;
    }
    if (custom::IsWid(name)) {
        const std::wstring source = folder + name;
        std::wstring err, text = ReadTextFileUtf8(source, err);
        if (!err.empty() || Trim(custom::Section(text, L"WidgetXAML")).empty()) {
            Status(L"Not a widget file: it needs a // ==WidgetXAML== section.");
            return false;
        }
        const std::wstring info = custom::Section(text, L"WidgetInfo");
        const std::wstring title = FolderName(NameLine(info), FolderName(Stem(name), L"widget"));
        installed = title + L"/" + title + L".wid";
        const std::wstring to = ContentDir() + title + L"\\" + title + L".wid";
        CreateDirectoryW((ContentDir() + title).c_str(), nullptr);
        if (_wcsicmp(source.c_str(), to.c_str()) && PathFileExistsW(to.c_str()) &&
            MessageBoxW(g_form, (name + L" is already in the content folder. Replace it?").c_str(),
                        L"Custom widget", MB_YESNO | MB_ICONQUESTION) != IDYES) return false;
        const int seconds = ScriptSeconds(info);
        if (!WriteUtf8(to, text)) {
            Status(L"Could not copy " + name);
            return false;
        }
        GrantRead(to);
        CopyImages(to, folder, ContentDir() + title + L"\\", true);
        const std::wstring data = ContentDir() + custom::DataName(installed);
        if (!PathFileExistsW(data.c_str())) WriteUtf8(data, L"");
        GrantRead(data);
        allowed = ApproveScript(installed, custom::Section(text, L"function"), seconds);
    } else {
        const std::wstring title = FolderName(Stem(name), L"widget");
        installed = title + L"/" + name;
        CreateDirectoryW((ContentDir() + title).c_str(), nullptr);
        for (const std::wstring& file : {name, custom::DataName(name)}) {
            const std::wstring from = folder + file, to = ContentDir() + title + L"\\" + file;
            if (!PathFileExistsW(from.c_str())) continue;
            if (_wcsicmp(from.c_str(), to.c_str())) {
                if (PathFileExistsW(to.c_str()) &&
                    MessageBoxW(g_form, (file + L" is already in the content folder. Replace it?").c_str(),
                                L"Custom widget", MB_YESNO | MB_ICONQUESTION) != IDYES) continue;
                if (!CopyFileW(from.c_str(), to.c_str(), FALSE)) {
                    Status(L"Could not copy " + file);
                    return false;
                }
            }
            GrantRead(to);
            if (file == name) CopyImages(to, folder, ContentDir() + title + L"\\", true);
        }
    }
    return true;
}

void AddCustomWidget() {
    WCHAR path[MAX_PATH] = L"";
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_form;
    ofn.lpstrFilter = L"Custom widgets (*.wid, *.xaml)\0*.wid;*.xaml\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_NOCHANGEDIR | OFN_FILEMUSTEXIST;
    if (!GetOpenFileNameW(&ofn)) return;
    const std::wstring source = path;
    const size_t slash = source.find_last_of(L'\\') + 1;
    const std::wstring name = source.substr(slash);
    bool allowed = true;
    std::wstring installed;
    if (!InstallCustomWidget(source.substr(0, slash), name, allowed, installed)) return;
    Item n = NewItem(kText, L"", L"{xaml}" + installed);
    n.x = 0.5;
    n.y = 0.6;
    n.w = 0.3;
    n.size = 0.035;
    FreeSpot(n);
    g_items.push_back(n);
    g_sel = (int)g_items.size() - 1;
    Changed();
    SaveConfig();
    SyncScripts();
    Status(allowed ? L"Added " + name + L"."
                   : L"Added " + name + L" without running its code.");
}

void ImportLayout() {
    WCHAR path[MAX_PATH] = L"";
    if (!PickLayoutZip(path, false)) return;
    EnsureContentDir();
    const std::wstring unpack = ContentDir() + L"_import-" + std::to_wstring(GetTickCount64());
    CreateDirectoryW(unpack.c_str(), nullptr);
    std::wstring err, text;
    Status(L"Unzipping ...");
    if (RunTar(L"-x -f \"" + std::wstring(path) + L"\" -C \"" + unpack + L"\"")) {
        text = ReadTextFileUtf8(unpack + L"\\layout.lwl", err);
    }
    if (text.empty()) {
        DeleteTree(unpack);
        Status(L"Not a widget layout zip.");
        return;
    }
    const std::wstring title = FolderName(NameLine(text), FolderName(Stem(path), L"layout"));
    std::wstring layout = title;
    for (int n = 2; PathFileExistsW((ContentDir() + layout).c_str()); n++) {
        layout = title + L" (" + std::to_wstring(n) + L")";
    }
    if (!MoveFileW(unpack.c_str(), (ContentDir() + layout).c_str())) {
        DeleteTree(unpack);
        Status(L"Could not create the folder " + layout);
        return;
    }
    const std::wstring folder = ContentDir() + layout + L"\\";
    bool replace = false;
    if (std::any_of(g_items.begin(), g_items.end(), [](const Item& i) { return i.kind != kElement; })) {
        const int answer = MessageBoxW(g_form, L"Replace the widgets you have now?\n\nNo adds the imported ones to them.",
                                       L"Import widget layout", MB_YESNOCANCEL | MB_ICONQUESTION);
        if (answer == IDCANCEL) {
            DeleteTree(ContentDir() + layout);
            return;
        }
        replace = answer == IDYES;
    }
    const std::vector<Entry> entries = ReadEntries(text);
    const auto parts = std::count_if(entries.begin(), entries.end(), [](const Entry& e) {
        return std::any_of(e.begin(), e.end(), [](auto& kv) { return kv.first == L"match"; });
    });
    const bool applyParts = parts && MessageBoxW(g_form, (L"This layout also hides or moves " + std::to_wstring(parts) +
                                                 L" lock screen part(s), such as icons or the PIN prompt. Apply them?").c_str(),
                                                 L"Import widget layout", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
    const size_t before = g_items.size();
    std::vector<std::pair<std::wstring, std::wstring>> installed;
    int added = 0, addedParts = 0, skipped = 0;
    for (Entry e : entries) {
        std::wstring file, custom;
        bool element = false, hasText = false;
        for (auto& kv : e) {
            if (kv.first == L"match") element = true;
            else if (kv.first == L"file") file = kv.second;
            else if (kv.first == L"text") {
                hasText = true;
                if (kv.second.rfind(L"{xaml}", 0) == 0) custom = kv.second.substr(6);
            }
        }
        if (element) {
            if (applyParts) {
                AddEntry(e);
                addedParts++;
            }
            continue;
        }
        bool ok = added < 50 && (!file.empty() || hasText);
        if (ok && !file.empty()) {
            ok = PlainName(file) && PathFileExistsW((folder + file).c_str());
            if (ok) {
                for (auto& kv : e) if (kv.first == L"file") kv.second = layout + L"/" + file;
                RememberCopy(layout + L"/" + file);
            }
        }
        if (ok && !custom.empty()) {
            auto done = std::find_if(installed.begin(), installed.end(), [&](auto& p) { return p.first == custom; });
            std::wstring now;
            bool allowed = true;
            if (done != installed.end()) now = done->second;
            else if ((ok = PlainName(custom) && PathFileExistsW((folder + custom).c_str()))) {
                g_importing = true;
                ok = InstallCustomWidget(folder, custom, allowed, now);
                g_importing = false;
                if (ok) {
                    installed.push_back({custom, now});
                    CopyTree(folder + Stem(custom) + L".files", ContentDir() + now.substr(0, now.find(L'/')), true);
                }
            }
            if (ok) for (auto& kv : e) if (kv.first == L"text") kv.second = L"{xaml}" + now;
        }
        if (!ok) {
            skipped++;
            continue;
        }
        AddEntry(e);
        Item& it = g_items.back();
        it.x = Clampd(it.x, 0, 1);
        it.y = Clampd(it.y, 0, 1);
        added++;
    }
    if (added || addedParts) {
        const auto end = g_items.begin() + before;
        g_items.erase(std::remove_if(g_items.begin(), end, [&](const Item& old) {
            if (old.kind != kElement) return replace && added;
            return addedParts && (replace || std::any_of(end, g_items.end(), [&](const Item& now) {
                return now.kind == kElement && !_wcsicmp(now.match.c_str(), old.match.c_str());
            }));
        }), end);
        g_sel = (int)g_items.size() - 1;
        Changed();
        if (!installed.empty()) {
            SaveConfig();
            SyncScripts();
        }
    }
    const std::wstring prefix = layout + L"/";
    const bool folderUsed = std::any_of(g_items.begin(), g_items.end(), [&](const Item& i) {
        return !_wcsnicmp(i.file.c_str(), prefix.c_str(), prefix.size()) ||
               i.text.find(L"{xaml}" + prefix) != std::wstring::npos;
    });
    if (!folderUsed) DeleteTree(ContentDir() + layout);
    Status(L"Imported " + std::to_wstring(added) + L" widget(s) and " + std::to_wstring(addedParts) + L" lock screen part(s) into " + layout +
           (skipped ? L", skipped " + std::to_wstring(skipped) + L" (missing file or not a widget)." : std::wstring(L".")));
}

void ExportLayout() {
    const std::vector<Item> items = g_items;
    if (items.empty()) {
        Status(L"Add a widget first, then export the layout.");
        return;
    }
    std::wstring title = L"My layout";
    if (!TextDialog(L"Layout name", title, L"Name this layout:")) return;
    title = FolderName(title, L"My layout");
    WCHAR path[MAX_PATH] = L"";
    lstrcpynW(path, (title + L".zip").c_str(), MAX_PATH);
    if (!PickLayoutZip(path, true)) return;
    std::wstring target = path;
    if (target.size() < 4 || _wcsicmp(target.c_str() + target.size() - 4, L".zip")) target += L".zip";

    WCHAR temp[MAX_PATH] = L"";
    GetTempPathW(MAX_PATH, temp);
    const std::wstring stage = std::wstring(temp) + L"lockwidget-export-" + std::to_wstring(GetTickCount64());
    if (!CreateDirectoryW(stage.c_str(), nullptr)) {
        Status(L"Could not export the layout.");
        return;
    }
    std::vector<std::pair<std::wstring, std::wstring>> staged;
    auto add = [&](std::wstring source, bool mayRename) {
        const std::wstring from = ResolvePath(source);
        std::replace(source.begin(), source.end(), L'\\', L'/');
        if (IsDataFile(source)) return std::wstring();
        for (auto& f : staged) if (!_wcsicmp(f.first.c_str(), source.c_str())) return f.second;
        const std::wstring leaf = source.substr(source.find_last_of(L'/') + 1);
        std::wstring name = leaf;
        if (name[0] == L'@') name[0] = L'_';
        const size_t dot = std::min(leaf.find_last_of(L'.'), leaf.size());
        for (int n = 2; mayRename && PathFileExistsW((stage + L"\\" + name).c_str()); n++) {
            name = leaf.substr(0, dot) + L" (" + std::to_wstring(n) + L")" + leaf.substr(dot);
        }
        if (!CopyFileW(from.c_str(), (stage + L"\\" + name).c_str(), TRUE)) return std::wstring();
        staged.push_back({source, name});
        return name;
    };
    std::wstring layout = L"# name=" + title + L"\r\n";
    int exported = 0, skipped = 0;
    for (Item item : items) {
        if (item.kind == kElement) {
            layout += L"\r\n" + SerializeItem(item);
            exported++;
            continue;
        }
        bool ok = true;
        if (!item.file.empty()) ok = !(item.file = add(item.file, true)).empty();
        if (ok && item.text.rfind(L"{xaml}", 0) == 0) {
            const std::wstring source = item.text.substr(6);
            const std::wstring name = custom::SafeName(source) ? add(source, false) : L"";
            ok = !name.empty();
            if (ok) {
                const size_t slash = source.find(L'/');
                if (slash != std::wstring::npos) {
                    CopyTree(ContentDir() + source.substr(0, slash), stage + L"\\" + Stem(name) + L".files", false);
                } else {
                    CopyImages(ContentDir() + source, ContentDir(), stage + L"\\" + Stem(name) + L".files\\", false);
                }
            }
            if (ok) item.text = L"{xaml}" + name;
        }
        if (!ok) {
            skipped++;
            continue;
        }
        layout += L"\r\n" + SerializeItem(item);
        exported++;
    }
    Status(L"Zipping ...");
    bool ok = exported && WriteUtf8(stage + L"\\layout.lwl", layout);
    std::wstring names;
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((stage + L"\\*").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            const std::wstring name = fd.cFileName;
            if (name != L"." && name != L"..") names += L" \"" + name + L"\"";
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    ok = ok && RunTar(L"-a -c -f \"" + target + L"\" -C \"" + stage + L"\" --" + names);
    DeleteTree(stage);
    if (!ok) {
        Status(L"Could not export the layout.");
        return;
    }
    Status(L"Exported " + std::to_wstring(exported) + L" item(s) to " + target +
           (skipped ? L", left out " + std::to_wstring(skipped) + L" (file missing or outside the content folder)."
                    : std::wstring(L".")));
}

constexpr int IdSaved = 1000;
std::vector<std::wstring> g_saved;
HMENU g_addMenu = nullptr;
int g_savedDelete = -1;

void FindSaved(const std::wstring& sub) {
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((ContentDir() + sub + L"*").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) return;
    do {
        const std::wstring name = fd.cFileName;
        if (name == L"." || name == L".." || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (sub.empty() && name.rfind(L"_import-", 0) != 0) FindSaved(name + L"/");
        } else if (custom::IsWid(name) ||
                   (name.size() > 5 && !_wcsicmp(name.c_str() + name.size() - 5, L".xaml"))) {
            if (g_saved.size() < 40) g_saved.push_back(sub + name);
        }
    } while (FindNextFileW(find, &fd));
    FindClose(find);
}

void SavedMenu(HMENU menu, UINT position) {
    if (menu != g_addMenu) return;
    const int index = (int)GetMenuItemID(menu, (int)position) - IdSaved;
    if (index < 0 || index >= (int)g_saved.size()) return;
    HMENU popup = CreatePopupMenu();
    AppendMenuW(popup, MF_STRING, 1, L"Delete this widget permanently");
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RECURSE | TPM_RIGHTBUTTON,
                                     pt.x, pt.y, g_form, nullptr);
    DestroyMenu(popup);
    if (cmd == 1) {
        g_savedDelete = index;
        EndMenu();
    }
}

void DeleteSaved(const std::wstring& name) {
    if (MessageBoxW(g_form, (L"Permanently delete " + name + L"? This removes its files, the pictures in its folder "
                             L"and every copy of it on the lock screen. It cannot be undone.").c_str(),
                    L"Delete widget", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) return;
    StopScript(name);
    if (!DeleteFileW((ContentDir() + name).c_str())) {
        Status(L"Could not delete " + name);
        SyncScripts();
        return;
    }
    DeleteFileW(ScriptPath(name).c_str());
    DeleteFileW((ScriptPath(name) + L".review.txt").c_str());
    DeleteFileW((ContentDir() + custom::DataName(name)).c_str());
    DeleteFileW((ContentDir() + custom::SettingsName(name)).c_str());
    const size_t slash = name.find(L'/');

    const std::wstring text = L"{xaml}" + name;
    for (size_t i = g_items.size(); i-- > 0;) {
        if (!_wcsicmp(g_items[i].text.c_str(), text.c_str())) g_items.erase(g_items.begin() + i);
    }

    if (slash != std::wstring::npos && PlainName(name.substr(0, slash))) {
        const std::wstring folder = ContentDir() + name.substr(0, slash), prefix = name.substr(0, slash + 1);
        bool shared = std::any_of(g_items.begin(), g_items.end(), [&](const Item& i) {
            return !_wcsnicmp(i.file.c_str(), prefix.c_str(), prefix.size()) ||
                   i.text.find(L"{xaml}" + prefix) != std::wstring::npos;
        });
        for (PCWSTR pattern : {L"\\*.wid", L"\\*.xaml"}) {
            WIN32_FIND_DATAW fd;
            HANDLE find = FindFirstFileW((folder + pattern).c_str(), &fd);
            if (find == INVALID_HANDLE_VALUE) continue;
            shared = true;
            FindClose(find);
        }
        if (!shared) DeleteTree(folder);
    }
    g_sel = -1;
    Changed();
    SaveConfig();
    SyncScripts();
    Status(L"Deleted " + name + L".");
}

void AddSaved(const std::wstring& name) {
    const std::wstring why = TooLarge(ContentDir() + name, kTextFile);
    if (!why.empty()) {
        ShowTooLarge(why);
        return;
    }
    bool allowed = true;
    if (custom::IsWid(name) && !PathFileExistsW(ScriptPath(name).c_str())) {
        std::wstring err, text = ReadTextFileUtf8(ContentDir() + name, err);
        if (!err.empty()) {
            Status(L"Could not read " + name);
            return;
        }
        allowed = ApproveScript(name, custom::Section(text, L"function"),
                                ScriptSeconds(custom::Section(text, L"WidgetInfo")));
    }
    GrantRead(ContentDir() + name);
    Item n = NewItem(kText, L"", L"{xaml}" + name);
    n.x = 0.5;
    n.y = 0.6;
    n.w = 0.3;
    n.size = 0.035;
    FreeSpot(n);
    g_items.push_back(n);
    g_sel = (int)g_items.size() - 1;
    Changed();
    SaveConfig();
    SyncScripts();
    Status(allowed ? L"Added " + name + L"." : L"Added " + name + L" without running its code.");
}

void AddWidget() {
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, L"Retro player");
    AppendMenuW(menu, MF_STRING, 2, L"Lyrics player");
    AppendMenuW(menu, MF_STRING, 7, L"Lyrics");
    AppendMenuW(menu, MF_STRING, 8, L"Player");
    AppendMenuW(menu, MF_STRING, 3, L"Spotify player");
    g_saved.clear();
    g_savedDelete = -1;
    FindSaved(L"");
    if (!g_saved.empty()) AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    for (size_t i = 0; i < g_saved.size(); i++) {
        std::wstring label = Stem(g_saved[i]);
        for (size_t j = 0; j < g_saved.size(); j++) {
            if (j != i && !_wcsicmp(Stem(g_saved[j]).c_str(), label.c_str())) {
                label = g_saved[i];
                break;
            }
        }
        for (size_t at = 0; (at = label.find(L'&', at)) != std::wstring::npos; at += 2) label.insert(at, 1, L'&');
        AppendMenuW(menu, MF_STRING, IdSaved + (int)i, label.c_str());
    }
    if (!g_saved.empty()) AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 6, L"Custom widget (.wid)...");
    POINT pt;
    GetCursorPos(&pt);
    g_addMenu = menu;
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD, pt.x, pt.y, 0, g_form, nullptr);
    g_addMenu = nullptr;
    DestroyMenu(menu);
    if (g_savedDelete >= 0) {
        DeleteSaved(g_saved[g_savedDelete]);
        return;
    }
    if (cmd >= IdSaved && cmd < IdSaved + (int)g_saved.size()) AddSaved(g_saved[cmd - IdSaved]);
    if (cmd == 6) AddCustomWidget();
    if ((cmd < 1 || cmd > 3) && cmd != 7 && cmd != 8) return;
    Item n = NewItem(kText, L"", cmd == 1 ? L"{retro}" : cmd == 3 ? L"{spotify}" : L"{lyrics}");
    if (cmd == 7) n.hidden = lyricsw::kPlayerBits;
    if (cmd == 8) n.hidden = lyricsw::kLyricsBits;
    n.x = 0.5;
    n.y = cmd == 1 ? 0.7 : 0.6;
    n.w = 0.3;
    n.size = 0.035;
    FreeSpot(n);
    g_items.push_back(n);
    g_sel = (int)g_items.size() - 1;
    Changed();
    Status(cmd == 3 ? L"Right-click the Spotify card for colors. \"This widget\" resizes its parts."
                    : L"Right-click a part of the player to change its color or corners.");
}

void ApplyScriptChanges(const std::wstring& name) {
    std::wstring error;
    const std::wstring text = ReadTextFileUtf8(ResolvePath(name), error);
    if (!error.empty()) {
        Status(L"Could not read " + name);
        return;
    }
    const bool allowed = ApproveScript(name, custom::Section(text, L"function"),
                                       ScriptSeconds(custom::Section(text, L"WidgetInfo")));
    SyncScripts();
    Status(allowed ? L"Script changes applied." : L"Not allowed: this widget's script is off.");
}

void EditWidget(const std::wstring& name) {
    std::wstring path = ResolvePath(name);
    std::replace(path.begin(), path.end(), L'/', L'\\');
    OpenInNotepad(path);
}

constexpr int IdFork = 900;

const wchar_t* const kForkSpotify = LR"WID(<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        Width="320" Padding="16" CornerRadius="12" Background="{set:back}">
  <StackPanel>
    <StackPanel Orientation="Horizontal">
      <Border Visibility="{set:art}" x:Name="media_art" Width="64" Height="64" CornerRadius="6" Background="#FF2A2A2A"/>
      <StackPanel Width="212" Margin="12,0,0,0" VerticalAlignment="Center">
        <TextBlock Text="{title|No music}" FontSize="18" FontWeight="Bold" Foreground="White" TextTrimming="CharacterEllipsis"/>
        <TextBlock Text="{artist}" FontSize="14" Foreground="#FFB3B3B3" TextTrimming="CharacterEllipsis"/>
      </StackPanel>
    </StackPanel>
    <ProgressBar Value="{progress}" Maximum="100" Margin="0,14,0,4" Foreground="{set:accent}" Background="#FF5E5E5E"/>
    <Grid>
      <TextBlock Text="{position|00:00}" FontSize="11" Foreground="#FFB3B3B3"/>
      <TextBlock Text="{duration|00:00}" FontSize="11" Foreground="#FFB3B3B3" HorizontalAlignment="Right"/>
    </Grid>
    <StackPanel Orientation="Horizontal" HorizontalAlignment="Center">
      <Border x:Name="media_prev" Padding="14" Background="Transparent">
        <TextBlock Text="&#xE892;" FontFamily="Segoe MDL2 Assets" FontSize="18" Foreground="White"/>
      </Border>
      <Border x:Name="media_playpause" Padding="14" Background="Transparent">
        <TextBlock Text="{playicon}" FontFamily="Segoe MDL2 Assets" FontSize="22" Foreground="White"/>
      </Border>
      <Border x:Name="media_next" Padding="14" Background="Transparent">
        <TextBlock Text="&#xE893;" FontFamily="Segoe MDL2 Assets" FontSize="18" Foreground="White"/>
      </Border>
    </StackPanel>
  </StackPanel>
</Border>
)WID";

const wchar_t* const kForkLyrics = LR"WID(<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" Width="600">
  <!-- lyrics -->
  <TextBlock Text="{lyric}" Height="80" FontSize="30" FontWeight="Bold" Foreground="{set:lyric}" TextWrapping="Wrap" TextAlignment="Center"/>
  <TextBlock Text="{nextlyric}" Height="60" FontSize="22" Foreground="{set:next}" TextWrapping="Wrap" TextAlignment="Center"/>
  <!-- /lyrics -->
  <!-- player -->
  <StackPanel Orientation="Horizontal" Margin="0,8,0,0">
    <Border Visibility="{set:art}" x:Name="media_art" Width="130" Height="130" CornerRadius="10" Background="#40FFFFFF"/>
    <StackPanel Width="450" Margin="20,0,0,0" VerticalAlignment="Center">
      <TextBlock Text="{artist}" FontSize="18" Foreground="#FFE4EEFC" TextTrimming="CharacterEllipsis"/>
      <TextBlock Text="{title|No music}" FontSize="28" FontWeight="Bold" Foreground="White" TextTrimming="CharacterEllipsis"/>
      <ProgressBar Value="{progress}" Maximum="100" Margin="0,12,0,6" Foreground="White" Background="#FF7F9FD0"/>
      <StackPanel Orientation="Horizontal" HorizontalAlignment="Center">
        <Border x:Name="media_prev" Padding="16,6" Background="Transparent">
          <TextBlock Text="&#xE892;" FontFamily="Segoe MDL2 Assets" FontSize="22" Foreground="White"/>
        </Border>
        <Border x:Name="media_playpause" Padding="16,6" Background="Transparent">
          <TextBlock Text="{playicon}" FontFamily="Segoe MDL2 Assets" FontSize="26" Foreground="White"/>
        </Border>
        <Border x:Name="media_next" Padding="16,6" Background="Transparent">
          <TextBlock Text="&#xE893;" FontFamily="Segoe MDL2 Assets" FontSize="22" Foreground="White"/>
        </Border>
      </StackPanel>
    </StackPanel>
  </StackPanel>
  <!-- /player -->
</StackPanel>
)WID";

const wchar_t* const kForkRetro = LR"WID(<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        Width="300" Padding="14" CornerRadius="14" Background="{set:body}">
  <StackPanel>
    <Border Padding="10" Background="#FF111111">
      <StackPanel>
        <TextBlock Text="{title|NO MUSIC}" FontFamily="Consolas" FontSize="18" Foreground="{set:screen}" TextTrimming="CharacterEllipsis"/>
        <TextBlock Text="{artist}" FontFamily="Consolas" FontSize="14" Foreground="{set:screen}" TextTrimming="CharacterEllipsis"/>
      </StackPanel>
    </Border>
    <ProgressBar Value="{progress}" Maximum="100" Margin="0,10" Foreground="#FF0000FF" Background="#FF111111"/>
    <StackPanel Orientation="Horizontal" HorizontalAlignment="Center">
      <Border x:Name="media_prev" Padding="18,8" Margin="3" Background="#FF9A9A9A">
        <TextBlock Text="&#xE892;" FontFamily="Segoe MDL2 Assets" Foreground="#FF111111"/>
      </Border>
      <Border x:Name="media_playpause" Padding="18,8" Margin="3" Background="#FF9A9A9A">
        <TextBlock Text="{playicon}" FontFamily="Segoe MDL2 Assets" Foreground="#FF111111"/>
      </Border>
      <Border x:Name="media_next" Padding="18,8" Margin="3" Background="#FF9A9A9A">
        <TextBlock Text="&#xE893;" FontFamily="Segoe MDL2 Assets" Foreground="#FF111111"/>
      </Border>
    </StackPanel>
  </StackPanel>
</Border>
)WID";

std::wstring TextFork(const Item& it, double& width) {
    std::wstring text = it.text;
    if (IsArtClock(text)) text = text.substr(text.find(L'}') + 1);
    size_t longest = 0, run = 0;
    for (wchar_t c : ExpandClock(text)) {
        run = c == L'\n' ? 0 : run + 1;
        longest = std::max(longest, run);
    }
    width = 60.0 * std::max<size_t>(longest, 4);
    auto attribute = [](const std::wstring& v) {
        std::wstring out;
        for (wchar_t c : v) {
            if (c == L'&') out += L"&amp;";
            else if (c == L'<') out += L"&lt;";
            else if (c == L'"') out += L"&quot;";
            else if (c == L'\n') out += L"&#10;";
            else out += c;
        }
        return out;
    };
    return L"<Grid xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\"\n"
           L"      xmlns:x=\"http://schemas.microsoft.com/winfx/2006/xaml\" MinWidth=\"" +
           std::to_wstring((int)width) + L"\">\n  <TextBlock Text=\"" + attribute(text) +
           L"\" FontSize=\"100\" FontFamily=\"{set:font}\" Foreground=\"{set:color}\" TextAlignment=\"Center\"/>\n</Grid>\n";
}

std::wstring Without(std::wstring text, const std::wstring& part) {
    const std::wstring open = L"<!-- " + part + L" -->", close = L"<!-- /" + part + L" -->";
    for (size_t a; (a = text.find(open)) != std::wstring::npos;) {
        const size_t b = text.find(close, a);
        if (b == std::wstring::npos) break;
        text.erase(a, b + close.size() - a);
    }
    return text;
}

bool ForkWidget(int hit, const std::wstring& as = L"") {
    if (hit < 0 || hit >= (int)g_items.size() || g_items[hit].kind != kText) return false;
    const Item source = g_items[hit];
    const bool custom = source.text.rfind(L"{xaml}", 0) == 0;
    const std::wstring old = custom ? source.text.substr(6) : L"";
    if (custom && !custom::SafeName(old)) return false;

    double size = source.size;
    std::wstring base, xaml, settings;
    if (custom) {
        const size_t slash = old.find(L'/');
        base = slash == std::wstring::npos ? Stem(old) : old.substr(0, slash);
        base += L" copy";
    } else if (source.text.rfind(L"{spotify}", 0) == 0) {
        base = L"My Spotify", xaml = kForkSpotify, size *= 11.0 / 14;
        settings = L"color|accent|Accent color|#FF1ED760\ncolor|back|Background|#E61F1F1F\ntoggle|art|Show album art|on\n";
    } else if (source.text.rfind(L"{lyrics}", 0) == 0) {
        base = L"My Lyrics", xaml = kForkLyrics, size *= 16.0 / 14;
        const std::wstring words = L"color|lyric|Current lyric color|#FFFFFFFF\ncolor|next|Next lyric color|#FFC9DCF5\n";
        const std::wstring art = L"toggle|art|Show album art|on\n";
        settings = words + art;
        if (source.hidden & lyricsw::kLyricsBits) {
            base = L"Player", xaml = Without(xaml, L"lyrics"), settings = art;
        } else if ((source.hidden & lyricsw::kPlayerBits) == lyricsw::kPlayerBits) {
            base = L"Lyrics", xaml = Without(xaml, L"player"), settings = words;
        }
    } else if (source.text.rfind(L"{retro}", 0) == 0) {
        base = L"My Retro Player", xaml = kForkRetro, size *= 12.0 / 14;
        settings = L"color|body|Body color|#FFC8C8C8\ncolor|screen|Screen text color|#FF00E000\n";
    } else {
        double width = 0;
        xaml = TextFork(source, width);
        settings = L"color|color|Color|" + std::wstring(IsClear(source.color) ? L"#FFFFFFFF" : source.color) +
                   L"\nchoice|font|Font|" + (source.font.empty() ? L"Segoe UI" : source.font) +
                   L"|Segoe UI,Segoe UI Light,Bahnschrift,Impact,Consolas,Georgia\n";
        base = IsArtClock(source.text) ? L"My Clock" : L"My Text";
        size *= width / 1400;
    }

    EnsureContentDir();
    if (!as.empty()) base = as;
    base = FolderName(base, L"widget");
    std::wstring title = base;
    for (int n = 2; PathFileExistsW((ContentDir() + title).c_str()); n++) title = base + L" " + std::to_wstring(n);
    const std::wstring folder = ContentDir() + title;
    const bool xamlFile = custom && !custom::IsWid(old);
    const std::wstring name = title + L"/" + title + (xamlFile ? L".xaml" : L".wid");
    const std::wstring file = folder + L"\\" + name.substr(title.size() + 1);

    bool made = false;
    if (custom) {
        const size_t slash = old.find(L'/');
        if (slash != std::wstring::npos) CopyTree(ContentDir() + old.substr(0, slash), folder, true);
        else CreateDirectoryW(folder.c_str(), nullptr);
        std::wstring from = ResolvePath(old);
        std::replace(from.begin(), from.end(), L'/', L'\\');
        const std::wstring copied = folder + from.substr(from.find_last_of(L'\\'));
        if (slash != std::wstring::npos) made = MoveFileW(copied.c_str(), file.c_str()) != FALSE;
        else made = CopyFileW(from.c_str(), file.c_str(), TRUE) != FALSE;
        if (slash == std::wstring::npos) CopyImages(file, ContentDir(), folder + L"\\", true);
    } else {
        CreateDirectoryW(folder.c_str(), nullptr);
        made = WriteUtf8(file, L"// ==WidgetInfo==\n// name=" + title +
                                   L"\n// ==/WidgetInfo==\n\n// ==Settings==\n" + settings +
                                   L"// ==/Settings==\n\n// ==WidgetXAML==\n" + xaml + L"// ==/WidgetXAML==\n");
    }
    if (!made) {
        Status(L"Could not create " + name);
        return false;
    }
    GrantRead(file);
    if (custom) {
        const std::wstring kept = ContentDir() + custom::SettingsName(name);
        if (CopyFileW((ContentDir() + custom::SettingsName(old)).c_str(), kept.c_str(), TRUE)) GrantRead(kept);
    }
    const std::wstring data = ContentDir() + custom::DataName(name);
    WriteUtf8(data, L"");
    GrantRead(data);

    Item& it = g_items[hit];
    it.text = it.preview = L"{xaml}" + name;
    it.size = size;
    Changed();
    if (as.empty()) {
        EditWidget(name);
        Status(L"Forked to " + name + L". Save in Notepad to see changes.");
    }
    return true;
}

struct Node { size_t begin = 0, end = 0; std::wstring name, label; bool named = false; std::vector<int> kids; };
struct Piece { std::wstring label; std::vector<std::pair<size_t, size_t>> path; };

bool Container(const std::vector<Node>& all, int id) {
    const Node& n = all[id];
    if (n.named || n.kids.empty()) return false;
    if (n.name == L"Grid" || n.name == L"Canvas" || n.name.find(L"Panel") != std::wstring::npos) return true;
    return (n.name == L"Border" || n.name == L"Viewbox") && n.kids.size() == 1 && Container(all, n.kids[0]);
}

void Collect(const std::vector<Node>& all, int id, std::vector<std::pair<size_t, size_t>>& path, std::vector<Piece>& out) {
    for (int kid : all[id].kids) {
        path.push_back({all[kid].begin, all[kid].end});
        if (Container(all, kid)) Collect(all, kid, path, out);
        else out.push_back({all[kid].label, path});
        path.pop_back();
    }
}

std::vector<Piece> Pieces(const std::wstring& x, size_t from) {
    std::vector<Node> all(1);
    std::vector<int> stack{0};
    for (size_t i = from; (i = x.find(L'<', i)) != std::wstring::npos;) {
        if (!x.compare(i, 4, L"<!--")) {
            const size_t e = x.find(L"-->", i + 4);
            if (e == std::wstring::npos) break;
            i = e + 3;
            continue;
        }
        size_t e = i + 1;
        for (wchar_t quote = 0; e < x.size() && (quote || x[e] != L'>'); e++) {
            if (quote) {
                if (x[e] == quote) quote = 0;
            } else if (x[e] == L'"' || x[e] == L'\'') quote = x[e];
        }
        if (e >= x.size()) break;
        if (x[i + 1] == L'/') {
            if (stack.size() == 1) break;
            all[stack.back()].end = e + 1;
            stack.pop_back();
            if (stack.size() == 1) break;
        } else {
            Node p;
            p.begin = i;
            const std::wstring tag = x.substr(i, e - i);
            const std::wstring name = tag.substr(1, tag.find_first_of(L" \t\r\n/", 1) - 1);
            p.name = p.label = name;
            p.named = tag.find(L"x:Name=") != std::wstring::npos;
            for (PCWSTR key : {L"x:Name=\"", L"Text=\""}) {
                const size_t a = tag.find(key);
                if (a == std::wstring::npos) continue;
                const size_t v = a + wcslen(key);
                p.label += L"  " + tag.substr(v, std::min<size_t>(tag.find(L'"', v) - v, 24));
                break;
            }
            const bool closed = x[e - 1] == L'/';
            if (closed) p.end = e + 1;
            const int id = (int)all.size();
            if (name.find(L'.') == std::wstring::npos) all[stack.back()].kids.push_back(id);
            all.push_back(p);
            if (!closed) stack.push_back(id);
        }
        i = e + 1;
    }
    if (stack.size() != 1 || all[0].kids.size() != 1) return {};
    std::vector<Piece> out;
    std::vector<std::pair<size_t, size_t>> path;
    Collect(all, all[0].kids[0], path, out);
    return out.size() >= 2 ? out : std::vector<Piece>{};
}

std::wstring KeepPieces(std::wstring x, const std::vector<Piece>& pieces, const std::vector<bool>& keep) {
    std::map<size_t, size_t> drop;
    for (size_t i = 0; i < pieces.size(); i++) {
        if (keep[i]) continue;
        for (auto [begin, end] : pieces[i].path) {
            bool used = false;
            for (size_t j = 0; j < pieces.size(); j++) {
                const size_t at = pieces[j].path.back().first;
                if (keep[j] && at >= begin && at < end) used = true;
            }
            if (!used) {
                drop[begin] = end;
                break;
            }
        }
    }
    for (auto it = drop.rbegin(); it != drop.rend(); ++it) x.erase(it->first, it->second - it->first);
    return x;
}

constexpr int IdSplit = 902;

void SplitWidget(int hit) {
    if (hit < 0 || hit >= (int)g_items.size() || g_items[hit].kind != kText) return;
    const Item original = g_items[hit];
    if (original.text.rfind(L"{xaml}", 0) != 0 || !custom::SafeName(original.text.substr(6))) return;
    const std::wstring name = original.text.substr(6);
    std::wstring error;
    const std::wstring text = ReadTextFileUtf8(ResolvePath(name), error);
    const size_t section = custom::IsWid(name) ? text.find(L"==WidgetXAML==") : 0;
    const std::vector<Piece> pieces =
        error.empty() && section != std::wstring::npos ? Pieces(text, section) : std::vector<Piece>{};
    if (pieces.empty()) {
        Status(L"This widget has only one piece, so there is nothing to split.");
        return;
    }
    std::wstring typed;
    for (size_t i = 0; i < pieces.size(); i++) {
        typed += (i ? L"\n" : L"") + std::to_wstring(i + 1) + L" " + pieces[i].label;
    }
    if (!TextDialog(L"Split widget", typed, L"Name each line. Same name = same widget.")) return;
    std::vector<std::wstring> names;
    std::vector<std::vector<bool>> groups;
    size_t line = 0;
    for (auto& raw : custom::Split(Trim(typed), L'\n')) {
        const std::wstring title = Trim(raw);
        if (line >= pieces.size() || title.empty()) {
            line = 0;
            break;
        }
        size_t g = 0;
        while (g < names.size() && _wcsicmp(names[g].c_str(), title.c_str())) g++;
        if (g == names.size()) {
            names.push_back(title);
            groups.emplace_back(pieces.size(), false);
        }
        groups[g][line++] = true;
    }
    if (line != pieces.size() || names.size() < 2) {
        Status(L"Not split: keep one name per line and use at least two different names.");
        return;
    }
    auto make = [&](int index, size_t g) {
        if (!ForkWidget(index, names[g])) return false;
        const std::wstring made = g_items[index].text.substr(6);
        std::wstring failed;
        const std::wstring copy = ReadTextFileUtf8(ResolvePath(made), failed);
        const std::wstring path = ContentDir() + made.substr(0, made.find(L'/')) + L"\\" + made.substr(made.find(L'/') + 1);
        if (!failed.empty() || !WriteUtf8(path, KeepPieces(copy, pieces, groups[g]))) return false;
        GrantRead(path);
        return true;
    };
    const size_t count = g_items.size();
    const double step = std::min(0.16, 0.9 / names.size());
    for (size_t g = names.size(); g-- > 0;) {
        int index = hit;
        if (g) {
            g_items.push_back(original);
            index = (int)g_items.size() - 1;
        }
        if (!make(index, g)) {
            g_items.erase(g_items.begin() + count, g_items.end());
            g_items[hit] = original;
            Changed();
            Status(L"Could not split the widget.");
            return;
        }
        g_items[index].y = std::max(0.0, std::min(1.0, original.y + (g - (names.size() - 1) / 2.0) * step));
    }
    g_sel = hit;
    Changed();
    Status(L"Split into " + std::to_wstring(names.size()) + L" widgets.");
}

bool PickColor(uint32_t now, std::wstring& out);

constexpr int IdSetting = 1000, kSettingStep = 50, IdSettingsReset = 901;

std::vector<custom::Setting> WidgetSettings(const std::wstring& widget) {
    std::wstring error;
    if (!custom::IsWid(widget)) return {};
    return custom::ReadSettings(ReadTextFileUtf8(ResolvePath(widget), error));
}

std::wstring SavedSettings(const std::wstring& widget) {
    std::wstring none;
    return ReadTextFileUtf8(ResolvePath(custom::SettingsName(widget)), none);
}

void SaveSettings(const std::wstring& widget, const std::wstring& text) {
    const std::wstring path = ContentDir() + custom::SettingsName(widget);
    if (!WriteUtf8(path, text)) {
        Status(L"Could not save the widget's settings.");
        return;
    }
    GrantRead(path);
    Repaint();
}

void SettingsMenu(HMENU menu, const std::vector<custom::Setting>& settings, const std::wstring& saved) {
    for (size_t i = 0; i < settings.size(); i++) {
        const custom::Setting& setting = settings[i];
        const UINT id = IdSetting + (UINT)i * kSettingStep;
        const std::wstring value = custom::SettingValue(setting, saved);
        if (setting.type == L"toggle") {
            AppendMenuW(menu, MF_STRING | (value == L"on" ? MF_CHECKED : 0), id, setting.label.c_str());
        } else if (setting.type == L"choice") {
            HMENU sub = CreatePopupMenu();
            const auto options = custom::Split(setting.options, L',');
            for (size_t n = 0; n < options.size() && n < kSettingStep; n++) {
                const size_t eq = options[n].find(L'=');
                const std::wstring is = eq == std::wstring::npos ? options[n] : options[n].substr(eq + 1);
                AppendMenuW(sub, MF_STRING | (is == value ? MF_CHECKED : 0), id + (UINT)n,
                            options[n].substr(0, eq).c_str());
            }
            AppendMenuW(menu, MF_POPUP, (UINT_PTR)sub, setting.label.c_str());
        } else {
            AppendMenuW(menu, MF_STRING, id, (setting.label + L"...").c_str());
        }
    }
    if (settings.empty()) return;
    AppendMenuW(menu, MF_STRING, IdSettingsReset, L"Reset widget settings");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
}

void ChangeSetting(const std::wstring& widget, const std::vector<custom::Setting>& settings, int cmd) {
    if (cmd == IdSettingsReset) {
        SaveSettings(widget, L"");
        return;
    }
    const size_t i = (cmd - IdSetting) / kSettingStep, n = (cmd - IdSetting) % kSettingStep;
    if (i >= settings.size()) return;
    const custom::Setting& setting = settings[i];
    const std::wstring saved = SavedSettings(widget);
    std::wstring value = custom::SettingValue(setting, saved);
    if (setting.type == L"toggle") {
        value = value == L"on" ? L"off" : L"on";
    } else if (setting.type == L"choice") {
        const auto options = custom::Split(setting.options, L',');
        if (n >= options.size()) return;
        const size_t eq = options[n].find(L'=');
        value = eq == std::wstring::npos ? options[n] : options[n].substr(eq + 1);
    } else if (setting.type == L"color") {
        const std::wstring alpha = value.size() == 9 ? value.substr(1, 2) : L"FF";
        const uint32_t now = value.size() >= 7 ? wcstoul(value.c_str() + value.size() - 6, nullptr, 16) : 0xFFFFFF;
        std::wstring hex;
        if (!PickColor(now, hex)) return;
        value = L"#" + alpha + hex;
    } else {
        if (!TextDialog(L"Widget setting", value, (setting.label + L":").c_str())) return;
        std::replace(value.begin(), value.end(), L'\n', L' ');
        double low = 0, high = 0;
        if (setting.type == L"number") {
            wchar_t* end = nullptr;
            double number = wcstod(value.c_str(), &end);
            if (end == value.c_str()) {
                Status(L"That is not a number.");
                return;
            }
            if (swscanf(setting.options.c_str(), L"%lf-%lf", &low, &high) == 2 && low <= high) {
                number = Clampd(number, low, high);
            }
            value = Num(number);
        }
    }
    std::wstring out;
    for (const auto& each : settings) {
        out += each.key + L"=" + (each.key == setting.key ? value : custom::SettingValue(each, saved)) + L"\n";
    }
    SaveSettings(widget, out);
}

void TextColorMenu(int hit) {
    if (hit != g_sel) Select(hit);
    const std::wstring shown = g_items[hit].text;
    const bool xaml = g_items[hit].kind == kText && shown.rfind(L"{xaml}", 0) == 0;
    const std::wstring widget = xaml ? shown.substr(6) : L"";
    const bool clock = IsArtClock(shown) && !xaml;
    HMENU menu = CreatePopupMenu();
    std::vector<custom::Setting> settings;
    if (xaml && custom::SafeName(widget)) {
        settings = WidgetSettings(widget);
        SettingsMenu(menu, settings, SavedSettings(widget));
        AppendMenuW(menu, MF_STRING, 5, L"Edit code...");
        if (custom::IsWid(widget)) AppendMenuW(menu, MF_STRING, 6, L"Apply script changes...");
    }
    if (g_items[hit].kind == kText) {
        AppendMenuW(menu, MF_STRING, IdFork, L"Fork as custom widget");
        if (xaml) AppendMenuW(menu, MF_STRING, IdSplit, L"Split into widgets...");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    }
    if (!xaml) {
        AppendMenuW(menu, MF_STRING, 1, L"Color...");
        AppendMenuW(menu, MF_STRING, 2, L"Reset color");
    }
    if (clock) {
        AppendMenuW(menu, MF_STRING, 3, L"Color and glass for this clock");
        AppendMenuW(menu, MF_STRING, 4, L"Colors for all clocks");
    }
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (cmd == 1) {
        SendMessageW(g_form, WM_COMMAND, IdColor, 0);
    } else if (cmd == 2) {
        Item* it = Sel();
        if (!it) return;
        it->color = L"#FFFFFFFF";
        it->colorSet = false;
        Changed();
    } else if (cmd == 3) {
        ThisClockDialog();
    } else if (cmd == 4) {
        ClockSettingsDialog();
    } else if (cmd == 5) {
        EditWidget(widget);
    } else if (cmd == 6) {
        ApplyScriptChanges(widget);
    } else if (cmd == IdSplit) {
        SplitWidget(hit);
    } else if (cmd == IdFork) {
        ForkWidget(hit);
    } else if (cmd == IdSettingsReset || cmd >= IdSetting) {
        ChangeSetting(widget, settings, cmd);
    }
}

bool PickColor(uint32_t now, std::wstring& out) {
    static COLORREF custom[16];
    CHOOSECOLORW cc{};
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = g_form;
    cc.rgbResult = RGB((now >> 16) & 255, (now >> 8) & 255, now & 255);
    cc.lpCustColors = custom;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (!ChooseColorW(&cc)) return false;
    WCHAR hex[8];
    wsprintfW(hex, L"%02X%02X%02X", GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
    out = hex;
    return true;
}

void AddVisualizer() {
    HMENU menu = CreatePopupMenu();
    for (int i = 0; i < viz::kStyles; i++) AppendMenuW(menu, MF_STRING, i + 1, viz::kStyleNames[i]);
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (cmd < 1 || cmd > viz::kStyles) return;
    Item n = NewItem(kText, L"", L"{viz}");
    viz::Look look;
    look.style = cmd - 1;
    n.retro = viz::Pack(look);
    n.x = 0.5;
    n.y = 0.6;
    n.w = 0.3;
    n.size = 0.035;
    FreeSpot(n);
    g_items.push_back(n);
    g_sel = (int)g_items.size() - 1;
    Changed();
    Status(L"Right-click the visualizer (or \"This widget\") for color and style; sliders set length and width.");
}

void VisualizerMenu() {
    Item* it = Sel();
    if (!it) return;
    viz::Look look = viz::Parse(it->retro);
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, L"Color 1 (left)...");
    AppendMenuW(menu, MF_STRING, 2, L"Color 2 (right)...");
    AppendMenuW(menu, MF_STRING, 3, L"Single color (use color 1)");
    const PCWSTR modes[] = {L"Rainbow", L"Moving rainbow", L"Album cover colors"};
    for (int i = 0; i < 3; i++) {
        AppendMenuW(menu, MF_STRING | (look.mode == i + 1 ? MF_CHECKED : 0), 20 + i, modes[i]);
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    for (int i = 0; i < viz::kStyles; i++) {
        AppendMenuW(menu, MF_STRING | (i == look.style ? MF_CHECKED : 0), 10 + i, viz::kStyleNames[i]);
    }
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (!cmd) return;
    std::wstring hex;
    if (cmd == 1) {
        if (!PickColor(look.a, hex)) return;
        look.a = wcstoul(hex.c_str(), nullptr, 16);
    } else if (cmd == 2) {
        if (!PickColor(look.b, hex)) return;
        look.b = wcstoul(hex.c_str(), nullptr, 16);
    } else if (cmd == 3) {
        look.b = look.a;
    } else if (cmd >= 20) {
        look.mode = cmd - 19;
    } else {
        look.style = cmd - 10;
    }
    if (cmd <= 3) look.mode = viz::kGradient;
    it = Sel();
    if (!it) return;
    it->retro = viz::Pack(look);
    Changed();
}

const PCWSTR kAnimKeys[] = {L"", L"fade", L"slide", L"zoom", L"drop", L"none"};
const PCWSTR kAnimNames[] = {L"Same as mod setting", L"Smooth fade", L"Slide up", L"Zoom",
                             L"Drop with bounce", L"Always show (never hide)"};
constexpr int kAnimCount = (int)ARRAYSIZE(kAnimKeys);
constexpr int IdAnim = 500;

void AppendAnimationMenu(HMENU menu, const Item& it) {
    HMENU sub = CreatePopupMenu();
    for (int i = 0; i < kAnimCount; i++) {
        AppendMenuW(sub, MF_STRING | (it.anim == kAnimKeys[i] ? MF_CHECKED : 0), IdAnim + i, kAnimNames[i]);
    }
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)sub, L"Animation");
}

void LyricsMenu(HWND h, int hit, int x, int y) {
    if (hit != g_sel) Select(hit);
    Item& it = g_items[hit];
    Graphics g(h);
    const RectF r = ItemRect(g, it);
    const double angle = -it.rot * 3.14159265358979 / 180;
    const double dx = x - (r.X + r.Width / 2), dy = y - (r.Y + r.Height / 2), k = r.Width / 600;
    const double lx = (dx * cos(angle) - dy * sin(angle)) / k + 300;
    const double top = lyricsw::StageHeight(it.lines, it.hidden);
    const PlayerTune tune = ParseTune(it.player);
    const double ly = (dx * sin(angle) + dy * cos(angle)) / k + lyricsw::TotalHeight(it.lines, it.hidden, tune) / 2;
    int part = 8;
    if (ly >= 0 && ly < top) {
        const double band = lyricsw::Before(it.lines) * lyricsw::kLine;
        part = ly >= band && ly < band + lyricsw::kLine ? 0 : 1;
    }
    const PlayerLayout pl = LayoutPlayer(top, tune);
    auto in = [&](double bx, double by, double bw, double bh) {
        return lx >= bx && lx < bx + bw && ly >= by && ly < by + bh;
    };
    if (in(pl.textX, pl.artistY, 586 - pl.textX, 26)) part = 2;
    if (in(pl.textX, pl.titleY, 600 - pl.textX, 38)) part = 3;
    if (in(pl.atX, pl.numY, pl.numW, pl.numSize * 1.4) || in(pl.lenX, pl.numY, pl.numW, pl.numSize * 1.4)) part = 4;
    if (in(pl.barX, pl.barY - 4, pl.barW, pl.barH + 8)) part = lx < pl.barX + 90 ? 5 : 6;
    if (in(300 - pl.btnW / 2 - pl.pitch, pl.btnY, 2 * pl.pitch + pl.btnW, pl.btnH)) part = 7;
    if (in(60, pl.artY, pl.art, pl.art)) part = 9;
    HMENU menu = CreatePopupMenu(), all = CreatePopupMenu();
    for (int i = 0; i < lyricsw::kParts - 1; i++) AppendMenuW(all, MF_STRING, 100 + i, lyricsw::kPartNames[i]);
    const std::wstring name = part == 9 ? L"Album cover" : lyricsw::kPartNames[part];
    if (part < 8) {
        AppendMenuW(menu, MF_STRING, 100 + part, (name + L" color...").c_str());
        AppendMenuW(menu, MF_STRING, 1, (L"Reset " + name).c_str());
    }
    const std::wstring hideName = part <= 1 ? L"lyrics" : name;
    if (part != 8) AppendMenuW(menu, MF_STRING, 4, (L"Hide " + hideName).c_str());
    if (it.hidden) AppendMenuW(menu, MF_STRING, 5, L"Show all hidden parts");
    if (!(it.hidden & lyricsw::kLyricsBits) && (it.hidden & lyricsw::kPlayerBits) != lyricsw::kPlayerBits) {
        AppendMenuW(menu, MF_STRING, 6, L"Separate lyrics from player");
    }
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)all, L"Other parts");
    AppendMenuW(menu, MF_STRING, 2, L"Reset all colors");
    AppendMenuW(menu, MF_STRING | (it.sharp ? 0 : MF_CHECKED), 3, L"Rounded corners");
    HMENU count = CreatePopupMenu(), source = CreatePopupMenu();
    for (int n = 1; n <= 7; n++) {
        AppendMenuW(count, MF_STRING | (it.lines == n ? MF_CHECKED : 0), 200 + n, std::to_wstring(n).c_str());
    }
    AppendMenuW(source, MF_STRING | (it.autoColor != L"album" ? MF_CHECKED : 0), 300, L"My colors");
    AppendMenuW(source, MF_STRING | (it.autoColor == L"album" ? MF_CHECKED : 0), 301, L"Album cover");
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)count, L"Lines shown");
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)source, L"Colors from");
    AppendMenuW(menu, MF_STRING, IdFork, L"Fork as custom widget");
    AppendAnimationMenu(menu, it);
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (!cmd) return;
    if (cmd == IdFork) {
        ForkWidget(hit);
        return;
    }
    if (cmd >= IdAnim && cmd < IdAnim + kAnimCount) {
        it.anim = kAnimKeys[cmd - IdAnim];
    } else if (cmd > 200 && cmd <= 207) {
        it.lines = cmd - 200;
    } else if (cmd == 4) {
        it.hidden |= 1 << (part <= 1 ? 0 : part);
    } else if (cmd == 5) {
        it.hidden = 0;
    } else if (cmd == 6) {
        const double unit = it.size * 16 / 600;
        Item words = it;
        words.hidden = lyricsw::kPlayerBits;
        words.y = it.y - LayoutPlayer(0, ParseTune(it.player)).height / 2 * unit;
        it.y += lyricsw::StageHeight(it.lines, it.hidden) / 2 * unit;
        it.hidden |= lyricsw::kLyricsBits;
        g_items.push_back(words);
        g_sel = (int)g_items.size() - 1;
    } else if (cmd == 300) {
        it.autoColor.clear();
    } else if (cmd == 301) {
        it.autoColor = L"album";
    } else if (cmd == 1) {
        it.autoColor.clear();
        it.retro = retro::SetColor(it.retro, part, L"", lyricsw::kParts);
    } else if (cmd == 2) {
        it.autoColor.clear();
        it.retro.clear();
    } else if (cmd == 3) {
        it.sharp = !it.sharp;
    } else {
        std::wstring hex;
        if (!PickColor(lyricsw::Colors(it.retro)[cmd - 100], hex)) return;
        it.retro = retro::SetColor(it.retro, cmd - 100, hex, lyricsw::kParts);
        it.autoColor.clear();
    }
    Changed();
}

void SpotifyMenu(HWND h, int hit, int x, int y) {
    if (hit != g_sel) Select(hit);
    Item& it = g_items[hit];
    Graphics g(h);
    const RectF r = ItemRect(g, it);
    const double angle = -it.rot * 3.14159265358979 / 180;
    const double dx = x - (r.X + r.Width / 2), dy = y - (r.Y + r.Height / 2), k = r.Width / 320;
    SpotState dummy;
    dummy.title = L"t";
    dummy.artist = L"a";
    const SpotScene scene = MakeSpotify(dummy, ParseTune(it.player));
    const double lx = (dx * cos(angle) - dy * sin(angle)) / k + 160;
    const double ly = (dx * sin(angle) + dy * cos(angle)) / k + scene.height / 2;
    auto in = [&](double bx, double by, double bw, double bh) {
        return lx >= bx && lx < bx + bw && ly >= by && ly < by + bh;
    };
    int part = 0, texts = 0;
    for (const auto& s : scene.shapes) {
        if (s.kind != SpotShape::Text) continue;
        if (in(s.x, s.y, s.w, s.h)) part = std::min(texts + 1, 3);
        texts++;
    }
    if (ly >= scene.height - 29 || in(284, 34, 24, 18)) part = 10;
    for (const auto& a : scene.hits) {
        if (!in(a.x, a.y, a.w, a.h)) continue;
        if (a.action == kSpotSeek) part = lx < a.x + a.w / 2 ? 8 : 9;
        else if (a.action == kSpotPlay) part = std::abs(lx - 160) < a.w / 4 ? 6 : 5;
        else if (a.action == kSpotShuffle || a.action == kSpotPrev || a.action == kSpotNext ||
                 a.action == kSpotRepeat) part = 4;
    }
    HMENU menu = CreatePopupMenu(), all = CreatePopupMenu();
    for (int i = 0; i < kSpotParts; i++) AppendMenuW(all, MF_STRING, 100 + i, kSpotPartNames[i]);
    const std::wstring name = kSpotPartNames[part];
    AppendMenuW(menu, MF_STRING, 100 + part, (name + L" color...").c_str());
    AppendMenuW(menu, MF_STRING, 1, (L"Reset " + name).c_str());
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)all, L"Other parts");
    const bool album = it.autoColor.rfind(L"album", 0) == 0;
    const std::wstring bg = SpotBackground(it.autoColor);
    const PCWSTR kBg[] = {L"", L"black", L"cover", L"glass", L"clear", L"liquid", L"blur1", L"blur2", L"blur3", L"blur4"};
    const PCWSTR kBgNames[] = {L"Card color", L"Keep black", L"Use cover color", L"Use glass", L"Transparent",
                               L"Liquid glass", L"Light", L"Medium", L"Strong", L"Max"};
    AppendMenuW(menu, MF_STRING | (!album && SpotColor(it.retro, 8, 0) == 0x1ED760 ? MF_CHECKED : 0), 3, L"Spotify green bar");
    HMENU background = CreatePopupMenu(), blurred = CreatePopupMenu();
    for (int i = 0; i < 10; i++) {
        AppendMenuW(i < 6 ? background : blurred, MF_STRING | (bg == kBg[i] ? MF_CHECKED : 0), 400 + i, kBgNames[i]);
    }
    AppendMenuW(background, MF_POPUP | (bg.rfind(L"blur", 0) == 0 ? MF_CHECKED : 0), (UINT_PTR)blurred,
                L"Blurred album cover");
    AppendMenuW(background, MF_STRING, 410, L"Custom color...");
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)background, L"Background");
    AppendMenuW(menu, MF_STRING | (it.sharp ? 0 : MF_CHECKED), 5, L"Rounded corners");
    AppendMenuW(menu, MF_STRING, 2, L"Reset all colors");
    HMENU source = CreatePopupMenu();
    AppendMenuW(source, MF_STRING | (album ? 0 : MF_CHECKED), 300, L"My colors");
    AppendMenuW(source, MF_STRING | (album ? MF_CHECKED : 0), 301, L"Album cover");
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)source, L"Colors from");
    AppendMenuW(menu, MF_STRING, IdFork, L"Fork as custom widget");
    AppendAnimationMenu(menu, it);
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (!cmd) return;
    if (cmd == IdFork) {
        ForkWidget(hit);
        return;
    }
    const std::wstring kept = part == 0 ? L"" : bg;
    if (cmd >= IdAnim && cmd < IdAnim + kAnimCount) {
        it.anim = kAnimKeys[cmd - IdAnim];
    } else if (cmd >= 400 && cmd < 410) {
        it.autoColor = SpotMode(album, kBg[cmd - 400]);
    } else if (cmd == 410) {
        std::wstring hex;
        if (!PickColor(SpotColor(it.retro, 0, 0x1F1F1F), hex)) return;
        it.retro = retro::SetColor(it.retro, 0, hex, kSpotParts);
        it.autoColor = SpotMode(false, bg == L"glass" || bg == L"liquid" ? bg : L"");
    } else if (cmd == 301) {
        it.autoColor = SpotMode(true, bg);
    } else if (cmd == 5) {
        it.sharp = !it.sharp;
    } else if (cmd == 300) {
        it.autoColor = SpotMode(false, bg);
    } else if (cmd == 1) {
        it.autoColor = SpotMode(false, kept);
        it.retro = retro::SetColor(it.retro, part, L"", kSpotParts);
    } else if (cmd == 3) {
        it.autoColor = SpotMode(false, bg);
        it.retro = retro::SetColor(it.retro, 8, L"1ED760", kSpotParts);
    } else if (cmd == 2) {
        it.autoColor.clear();
        it.retro.clear();
    } else {
        const uint32_t defaults[kSpotParts] = {0x1F1F1F, 0xFFFFFF, 0xB3B3B3, 0xB3B3B3, 0xD0D0D0, 0xFFFFFF,
                                               0x121212, 0x1ED760, 0xFF8A00, 0x5E5E5E, 0xB3B3B3};
        std::wstring hex;
        if (!PickColor(SpotColor(it.retro, cmd - 100, defaults[cmd - 100]), hex)) return;
        it.retro = retro::SetColor(it.retro, cmd - 100, hex, kSpotParts);
        it.autoColor = SpotMode(false, cmd == 100 ? L"" : bg);
    }
    Changed();
}

void RetroColorMenu(HWND h, int x, int y) {
    int hit = ItemAt(x, y);
    if (hit < 0 || !IsText(g_items[hit])) return;
    if (g_items[hit].kind == kText && g_items[hit].text.rfind(L"{viz}", 0) == 0) {
        if (hit != g_sel) Select(hit);
        VisualizerMenu();
        return;
    }
    if (g_items[hit].kind == kText && g_items[hit].text.rfind(L"{spotify}", 0) == 0) {
        SpotifyMenu(h, hit, x, y);
        return;
    }
    if (g_items[hit].kind == kText && g_items[hit].text.rfind(L"{lyrics}", 0) == 0) {
        LyricsMenu(h, hit, x, y);
        return;
    }
    if (g_items[hit].kind != kText || g_items[hit].text.rfind(L"{retro}", 0) != 0) {
        TextColorMenu(hit);
        return;
    }
    if (hit != g_sel) Select(hit);
    Item& it = g_items[hit];
    Graphics g(h);
    const RectF r = ItemRect(g, it);
    const double angle = -it.rot * 3.14159265358979 / 180;
    const double dx = x - (r.X + r.Width / 2), dy = y - (r.Y + r.Height / 2), k = r.Width / 300;
    const double lx = (dx * cos(angle) - dy * sin(angle)) / k + 150;
    const double ly = (dx * sin(angle) + dy * cos(angle)) / k + 88;
    auto in = [&](double bx, double by, double bw, double bh) {
        return lx >= bx && lx < bx + bw && ly >= by && ly < by + bh;
    };

    int part = 0;
    if (in(24, 14, 252, 70)) part = in(24, 14, 250, 68) ? 2 : 1;
    if (in(36, 24, 130, 24)) part = 3;
    if (in(36, 50, 100, 16)) part = 4;
    for (int i = 0; i < 4; i++) {
        const double level[] = {24, 36, 30, 40};
        if (in(212 + i * 14, 26, 10, 44)) part = ly >= 70 - level[i] ? 5 : 6;
    }
    for (int i = 0; i < 5; i++) {
        const double bx = 24 + i * 50;
        if (in(bx, 94, 48, 30)) part = 1;
        if (in(bx, 94, 47, 29)) part = 9;
        if (in(bx, 94, 45, 27)) part = i == 0 ? 8 : 7;
        if (in(bx + 14, 101, 18, 15)) part = 10;
    }
    if (in(24, 135, 252, 20)) part = in(24, 135, 250, 18) ? 12 : 1;
    if (in(27, 138, 90, 12)) part = 11;

    HMENU menu = CreatePopupMenu(), all = CreatePopupMenu();
    for (int i = 0; i < retro::kParts; i++) AppendMenuW(all, MF_STRING, 100 + i, retro::kPartNames[i]);
    const std::wstring name = retro::kPartNames[part];
    AppendMenuW(menu, MF_STRING, 100 + part, (name + L" color...").c_str());
    AppendMenuW(menu, MF_STRING, 1, (L"Reset " + name).c_str());
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)all, L"Other parts");
    AppendMenuW(menu, MF_STRING, 2, L"Reset all colors");
    AppendMenuW(menu, MF_STRING | (it.sharp ? 0 : MF_CHECKED), 3, L"Rounded corners");
    AppendMenuW(menu, MF_STRING, IdFork, L"Fork as custom widget");
    AppendAnimationMenu(menu, it);
    POINT pt;
    GetCursorPos(&pt);
    const int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_form, nullptr);
    DestroyMenu(menu);
    if (!cmd) return;
    if (cmd == IdFork) {
        ForkWidget(hit);
        return;
    }
    if (cmd >= IdAnim && cmd < IdAnim + kAnimCount) {
        it.anim = kAnimKeys[cmd - IdAnim];
    } else if (cmd == 3) {
        it.sharp = !it.sharp;
    } else if (cmd == 1) {
        it.retro = retro::SetColor(it.retro, part, L"");
    } else if (cmd == 2) {
        it.retro.clear();
    } else {
        const int chosen = cmd - 100;
        const uint32_t now = retro::Colors(it.retro)[chosen];
        static COLORREF custom[16];
        CHOOSECOLORW cc{};
        cc.lStructSize = sizeof(cc);
        cc.hwndOwner = g_form;
        cc.rgbResult = RGB((now >> 16) & 255, (now >> 8) & 255, now & 255);
        cc.lpCustColors = custom;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (!ChooseColorW(&cc)) return;
        WCHAR hex[8];
        wsprintfW(hex, L"%02X%02X%02X", GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
        it.retro = retro::SetColor(it.retro, chosen, hex);
    }
    Changed();
}

void Command(int id, int code) {
    Item* it = Sel();
    switch (id) {
        case IdScreen: if (code == CBN_SELCHANGE) UseScreen((int)SendMessageW(g_cmb, CB_GETCURSEL, 0, 0)); break;
        case IdNumW:
        case IdNumH: if (code == EN_CHANGE && !g_loading) ApplyLayout(); break;
        case IdList: if (code == LBN_SELCHANGE) Select((int)SendMessageW(g_list, LB_GETCURSEL, 0, 0)); break;
        case IdAddMedia: AddMedia(); break;
        case IdAddClock: AddClock(); break;
        case IdAddWidget: AddWidget(); break;
        case IdAddViz: AddVisualizer(); break;
        case IdImport: ImportLayout(); break;
        case IdExport: ExportLayout(); break;
        case IdAddText: {
            std::wstring t;
            if (!TextDialog(L"Add text", t)) break;
            Item n = NewItem(kText, L"", t);
            n.y = 0.3;
            g_items.push_back(n);
            g_sel = (int)g_items.size() - 1;
            Changed();
            break;
        }
        case IdEditText: {
            if (!it || it->kind != kText) break;
            std::wstring t = it->text;
            if (!TextDialog(L"Edit text", t)) break;
            it->text = it->preview = t;
            Changed();
            break;
        }
        case IdColor: {
            if (!it || !IsText(*it)) break;
            static COLORREF custom[16];
            Color c = HexColor(it->color);
            CHOOSECOLORW cc{};
            cc.lStructSize = sizeof(cc);
            cc.hwndOwner = g_form;
            cc.rgbResult = RGB(c.GetR(), c.GetG(), c.GetB());
            cc.lpCustColors = custom;
            cc.Flags = CC_FULLOPEN | CC_RGBINIT;
            if (!ChooseColorW(&cc)) break;
            WCHAR hex[16];
            wsprintfW(hex, L"#FF%02X%02X%02X", GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
            it->color = hex;
            it->colorSet = true;
            Changed();
            break;
        }
        case IdRemove:
            if (!it) break;
            if (it->kind == kElement && !it->hide) {
                it->hide = true;
                Changed();
                Status(L"Hidden. Untick \"Hide element\" to bring it back.");
                break;
            }
            g_items.erase(g_items.begin() + g_sel);
            Changed();
            break;
        case IdUp:
            if (g_sel > 0) { std::swap(g_items[g_sel], g_items[g_sel - 1]); g_sel--; Changed(); }
            break;
        case IdDown:
            if (it && g_sel < (int)g_items.size() - 1) { std::swap(g_items[g_sel], g_items[g_sel + 1]); g_sel++; Changed(); }
            break;
        case IdFill:
            if (!it || (it->kind != kImage && it->kind != kVideo)) break;
            it->x = it->y = 0.5;
            it->w = it->h = 1.0;
            it->rot = 0;
            it->stretch = true;
            Changed();
            break;
        case IdClockSettings: ClockSettingsDialog(); break;
        case IdThisClock: ThisClockDialog(); break;
        case IdThisWidget: WidgetDialog(); break;
        case IdOpacity: {
            const std::wstring part = it && it->kind == kElement ? Lower(it->match) : L"";
            OpacityDialog(ClockKitActive() && (part == L"@clock" || part == L"@date"));
            break;
        }
        case IdAddElement: {
            std::wstring m = ElementDialog();
            if (m.empty()) break;
            g_items.push_back(NewElement(m));
            g_sel = (int)g_items.size() - 1;
            Changed();
            break;
        }
        case IdAddAll:
            for (auto& c : kChoices) {
                if (!wcscmp(c.match, L"@status")) continue;
                bool exists = false;
                for (auto& e : g_items) if (e.kind == kElement && !_wcsicmp(e.match.c_str(), c.match)) exists = true;
                if (!exists) g_items.push_back(NewElement(c.match));
            }
            g_sel = (int)g_items.size() - 1;
            Changed();
            break;
        case IdStretch:
        case IdBehind:
        case IdHide: {
            if (!it) break;
            HWND box = id == IdStretch ? g_chkStretch : id == IdBehind ? g_chkBehind : g_chkHide;
            bool on = SendMessageW(box, BM_GETCHECK, 0, 0) == BST_CHECKED;
            (id == IdStretch ? it->stretch : id == IdBehind ? it->behind : it->hide) = on;
            Repaint();
            AutoSave();
            break;
        }
        case IdFree:
            g_free = SendMessageW(g_chkFree, BM_GETCHECK, 0, 0) == BST_CHECKED;
            SaveClock();
            Repaint();
            AutoSave();
            break;
        case IdUndo: StepHistory(-1); break;
        case IdRedo: StepHistory(1); break;
        case IdSave: SaveConfig(); break;
        case IdCenter:
            if (!it) break;
            it->x = it->y = 0.5;
            it->moved = true;
            UpdateHint();
            Repaint();
            AutoSave();
            break;
        case IdRevert:
            if (DeleteFileW(CfgFile().c_str()) || GetLastError() == ERROR_FILE_NOT_FOUND) {
                Status(L"widgets.txt deleted. The mod shows the single widget from the Windhawk settings again.");
            } else {
                Status(L"Could not delete widgets.txt (error " + std::to_wstring(GetLastError()) + L").");
            }
            break;
        case IdClose:
        case IDCANCEL: DestroyWindow(g_form); break;
    }
}

const Color kInk(255, 30, 30, 36);

Color g_paperA, g_paperB, g_accent;
HBRUSH g_backBrush = nullptr, g_listBrush = nullptr, g_pickBrush = nullptr;

std::shared_ptr<Bitmap> g_back;

Color TextOn(const Color& c) {
    auto lin = [](BYTE v) {
        const double x = v / 255.0;
        return x <= 0.04045 ? x / 12.92 : pow((x + 0.055) / 1.055, 2.4);
    };
    const double l = 0.2126 * lin(c.GetR()) + 0.7152 * lin(c.GetG()) + 0.0722 * lin(c.GetB());
    return l > 0.19 ? Color(255, 20, 20, 24) : Color(255, 240, 238, 250);
}

Color Blend(const Color& a, const Color& b) {
    return Color(255, (a.GetR() + b.GetR()) / 2, (a.GetG() + b.GetG()) / 2, (a.GetB() + b.GetB()) / 2);
}

COLORREF Ref(const Color& c) { return RGB(c.GetR(), c.GetG(), c.GetB()); }

void FreeTheme() {
    for (HBRUSH* b : {&g_backBrush, &g_listBrush, &g_pickBrush}) {
        if (*b) DeleteObject(*b);
        *b = nullptr;
    }
    g_back.reset();
}

Color ListColor() {
    const Color c = Blend(g_paperA, g_paperB);
    return Color(255, c.GetR() * 4 / 5, c.GetG() * 4 / 5, c.GetB() * 4 / 5);
}

void LoadTheme() {
    FreeTheme();
    g_paperA = g_paperB = Color(255, 52, 45, 78);
    g_accent = Color(255, 116, 96, 212);
    constexpr int n = 24;
    ReadWall(n, n);
    if (g_wall) {
        auto average = [](int x0, int y0, int x1, int y1) {
            int r = 0, g = 0, b = 0;
            for (int y = y0; y < y1; y++) {
                for (int x = x0; x < x1; x++) {
                    Color c;
                    g_wall->GetPixel(x, y, &c);
                    r += c.GetR(), g += c.GetG(), b += c.GetB();
                }
            }
            const int count = (x1 - x0) * (y1 - y0);
            return Color(255, r / count, g / count, b / count);
        };
        auto apart = [](const Color& a, const Color& b) {
            return abs(a.GetR() - b.GetR()) + abs(a.GetG() - b.GetG()) + abs(a.GetB() - b.GetB());
        };
        Color a = average(0, 0, n / 3, n), b = average(n - n / 3, 0, n, n);
        const Color top = average(0, 0, n, n / 3), bottom = average(0, n - n / 3, n, n);
        if (apart(top, bottom) > apart(a, b)) a = top, b = bottom;
        const Color mid = Blend(a, b);
        if (std::max({mid.GetR(), mid.GetG(), mid.GetB()}) >= 12) {
            g_paperA = a;
            g_paperB = b;
            const Color t = TextOn(mid);
            auto lift = [](int from, int to) { return (BYTE)((3 * from + to) / 4); };
            g_accent = Color(255, lift(mid.GetR(), t.GetR()), lift(mid.GetG(), t.GetG()), lift(mid.GetB(), t.GetB()));
        }
    }
    g_wallRead = false;
    g_wall.reset();
    g_listBrush = CreateSolidBrush(Ref(ListColor()));
    g_pickBrush = CreateSolidBrush(Ref(g_accent));
}

HBRUSH BackdropBrush(HDC dc, HWND control) {
    const POINT p = ControlPos(control);
    SetBrushOrgEx(dc, -p.x, -p.y, nullptr);
    return g_backBrush ? g_backBrush : (HBRUSH)GetStockObject(BLACK_BRUSH);
}

void DrawBackdrop(Graphics& g, const RECT& c) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    SolidBrush ink(kInk);
    LinearGradientBrush paper(RectF(0, 0, (REAL)c.right, (REAL)c.bottom), g_paperA, g_paperB,
                              LinearGradientModeForwardDiagonal);
    g.FillRectangle(&ink, 0, 0, c.right, c.bottom);
    auto round = [&](Brush& b, int x, int y, int w, int h, int r) {
        GraphicsPath path;
        RoundPath(path, RectF((REAL)S(x), (REAL)S(y), (REAL)S(w), (REAL)S(h)), (REAL)S(r));
        g.FillPath(&b, &path);
    };
    round(paper, 10, 8, 1080, 392, 14);
    const Point notch[] = {{S(184), 0}, {c.right, 0}, {c.right, S(44)}, {S(218), S(44)}};
    g.FillPolygon(&ink, notch, 4);
    round(paper, 10, 432, 1080, 238, 14);
    round(paper, 10, 408, 180, 60, 14);
    const Point slope[] = {{S(170), S(408)}, {S(186), S(408)}, {S(220), S(433)}, {S(170), S(433)}};
    g.FillPolygon(&paper, slope, 4);
    for (int x : {256, 532, 808}) round(ink, x, 444, 268, 214, 10);
    round(ink, 26, 18, 130, 26, 13);
    SolidBrush white(Color::White);
    Font font(L"Segoe UI", (REAL)S(13), FontStyleBold, UnitPixel);
    StringFormat mid;
    mid.SetAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    g.DrawString(L"Widgets", -1, &font, RectF((REAL)S(26), (REAL)S(18), (REAL)S(130), (REAL)S(26)), &mid, &white);
}

void EnsureBackdrop() {
    RECT c;
    GetClientRect(g_form, &c);
    if (g_backBrush || c.right <= 0 || c.bottom <= 0) return;
    g_back = std::make_shared<Bitmap>(c.right, c.bottom, PixelFormat32bppPARGB);
    {
        Graphics g(g_back.get());
        DrawBackdrop(g, c);
    }
    HBITMAP bitmap = nullptr;
    if (g_back->GetHBITMAP(Color(0, 0, 0), &bitmap) == Ok) {
        g_backBrush = CreatePatternBrush(bitmap);
        DeleteObject(bitmap);
    }
}

void PaintForm(HDC dc) {
    RECT c;
    GetClientRect(g_form, &c);
    EnsureBackdrop();
    if (g_backBrush) FillRect(dc, &c, g_backBrush);
}

Color ColorBehind(HWND control) {
    EnsureBackdrop();
    RECT r;
    GetClientRect(control, &r);
    const POINT p = ControlPos(control);
    Color c = kInk;
    if (g_back) g_back->GetPixel(p.x + r.right / 2, p.y + r.bottom / 2, &c);
    return c;
}

Color TextBehind(HWND control) { return TextOn(ColorBehind(control)); }

void DrawButton(const NMCUSTOMDRAW& d) {
    const HWND h = d.hdr.hwndFrom;
    const bool off = d.uItemState & CDIS_DISABLED, down = d.uItemState & CDIS_SELECTED, hot = d.uItemState & CDIS_HOT;
    FillRect(d.hdc, &d.rc, BackdropBrush(d.hdc, h));
    Graphics g(d.hdc);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
    const RECT& r = d.rc;
    RectF box((REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left - 1), (REAL)(r.bottom - r.top - 1));
    auto shade = [](double k) {
        auto part = [k](int v) { return (BYTE)std::min(255.0, v * k); };
        return Color(255, part(g_accent.GetR()), part(g_accent.GetG()), part(g_accent.GetB()));
    };
    const Color accent = down ? shade(0.8) : hot ? shade(1.18) : g_accent;
    SolidBrush fill(off ? Blend(Blend(g_accent, g_paperA), kInk) : accent);
    WCHAR label[96];
    GetWindowTextW(h, label, 96);
    const bool toggle = (GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK) == BS_AUTOCHECKBOX;
    Color ink = toggle ? TextBehind(h) : TextOn(off ? Blend(Blend(g_accent, g_paperA), kInk) : accent);
    SolidBrush text(Color(off ? 130 : 255, ink.GetR(), ink.GetG(), ink.GetB()));
    Font font(d.hdc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0));
    StringFormat mid;
    mid.SetLineAlignment(StringAlignmentCenter);
    if (toggle) {
        const bool on = SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
        const REAL tw = (REAL)S(34), th = (REAL)S(18), ty = box.Y + (box.Height - th) / 2;
        SolidBrush track(on ? accent : Color(255, 105, 102, 122)), knob(TextOn(on ? accent : Color(255, 105, 102, 122)));
        GraphicsPath path;
        RoundPath(path, RectF(box.X, ty, tw, th), th / 2);
        g.FillPath(&track, &path);
        g.FillEllipse(&knob, box.X + (on ? tw - th : 0) + S(3), ty + S(3), th - S(6), th - S(6));
        g.DrawString(label, -1, &font, RectF(box.X + tw + S(6), box.Y, box.Width - tw - S(6), box.Height), &mid, &text);
    } else {
        GraphicsPath path;
        RoundPath(path, box, box.Height / 2);
        g.FillPath(&fill, &path);
        mid.SetAlignment(StringAlignmentCenter);
        g.DrawString(label, -1, &font, box, &mid, &text);
    }
    if ((d.uItemState & CDIS_FOCUS) && (d.uItemState & CDIS_SHOWKEYBOARDCUES)) DrawFocusRect(d.hdc, &r);
}

void DrawLayer(const DRAWITEMSTRUCT& d) {
    FillRect(d.hDC, &d.rcItem, d.itemState & ODS_SELECTED ? g_pickBrush : g_listBrush);
    if ((int)d.itemID < 0) return;
    std::wstring s(SendMessageW(d.hwndItem, LB_GETTEXTLEN, d.itemID, 0) + 1, L'\0');
    SendMessageW(d.hwndItem, LB_GETTEXT, d.itemID, (LPARAM)s.data());
    RECT r = d.rcItem;
    r.left += S(10);
    r.right -= S(6);
    SetBkMode(d.hDC, TRANSPARENT);
    SetTextColor(d.hDC, Ref(TextOn(d.itemState & ODS_SELECTED ? g_accent : ListColor())));
    DrawTextW(d.hDC, s.c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
}

LRESULT CALLBACK FormProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w != 4) break;
            VeilStep();
            return 0;
        case WM_COMMAND: Command(LOWORD(w), HIWORD(w)); return 0;
        case WM_MENURBUTTONUP: SavedMenu((HMENU)l, (UINT)w); return 0;
        case kSlideMsg:
            if (g_sliding) {
                if (FAILED(DwmFlush())) Sleep(10);
                SlideTick(h, 0, 0, 0);
            }
            return 0;
        case WM_HSCROLL: {
            HWND bar = (HWND)l;
            if (bar == g_rCT.bar || bar == g_rCS.bar) {
                g_clockTop = Pos(g_rCT) / 100.0;
                g_clockSize = Pos(g_rCS) / 100.0;
                RowText(g_rCT, std::to_wstring(Pos(g_rCT)) + L"%");
                RowText(g_rCS, std::to_wstring(Pos(g_rCS)) + L"%");
                g_parts.boxes.erase(L"@clock");
                g_parts.boxes.erase(L"@date");
                RefreshParts();
                SaveClock();
                Record();
                Repaint();
                return 0;
            }
            Item* it = Sel();
            if (!it) return 0;
            if (bar == g_rW.bar) it->w = Pos(g_rW) / 100.0;
            else if (bar == g_rH.bar) it->h = Pos(g_rH) / 100.0;
            else if (bar == g_rT.bar) it->size = Pos(g_rT) / 1000.0;
            else if (bar == g_rRot.bar) it->rot = Pos(g_rRot);
            else if (bar == g_rLen.bar || bar == g_rTall.bar) {
                viz::Look look = viz::Parse(it->retro);
                look.length = Pos(g_rLen);
                look.tall = Pos(g_rTall);
                it->retro = viz::Pack(look);
            }
            SyncControls();
            Repaint();
            AutoSave();
            return 0;
        }
        case WM_ERASEBKGND:
            PaintForm((HDC)w);
            return 1;
        case WM_DRAWITEM:
            if (w != IdList) break;
            DrawLayer(*(DRAWITEMSTRUCT*)l);
            return TRUE;
        case WM_NOTIFY: {
            const NMHDR* n = (NMHDR*)l;
            WCHAR cls[16] = L"";
            GetClassNameW(n->hwndFrom, cls, 16);
            if (n->code != NM_CUSTOMDRAW || _wcsicmp(cls, L"Button")) break;
            const NMCUSTOMDRAW& d = *(NMCUSTOMDRAW*)l;
            if (d.dwDrawStage == CDDS_PREERASE || d.dwDrawStage == CDDS_PREPAINT) DrawButton(d);
            return CDRF_SKIPDEFAULT;
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORLISTBOX: {
            SetTextColor((HDC)w, Ref(m == WM_CTLCOLORLISTBOX ? TextOn(ListColor()) : TextBehind((HWND)l)));
            SetBkMode((HDC)w, TRANSPARENT);
            if (m == WM_CTLCOLORLISTBOX) {
                LOGBRUSH list{};
                GetObjectW(g_listBrush, sizeof(list), &list);
                SetBkColor((HDC)w, list.lbColor);
                return (LRESULT)g_listBrush;
            }
            WCHAR cls[32] = L"";
            GetClassNameW((HWND)l, cls, 32);
            if (!_wcsicmp(cls, L"Static") || !_wcsicmp(cls, TRACKBAR_CLASSW)) {
                return (LRESULT)BackdropBrush((HDC)w, (HWND)l);
            }
            SetDCBrushColor((HDC)w, Ref(ColorBehind((HWND)l)));
            return (LRESULT)GetStockObject(DC_BRUSH);
        }
        case WM_DESTROY:
            EndVeil();
            g_form = nullptr;
            g_sliding = false;
            g_resizing = false;
            CleanCopies();
            g_items.clear();
            g_history.clear();
            g_histPos = 0;
            g_drag = false;
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

double g_grabDist = 1, g_grabSize = 0, g_grabW = 0;
PointF g_grabCenter, g_grabHalf;

bool StartResize(HWND h, int x, int y);
void DoResize(int x, int y, bool snap);

bool StartResize(HWND h, int x, int y) {
    Item* it = Sel();
    if (!it || it->kind == kElement) return false;
    Graphics g(g_panel);
    RectF r = ItemRect(g, *it);
    const double a = it->rot * 3.14159265358979 / 180;
    g_grabCenter = PointF(r.X + r.Width / 2, r.Y + r.Height / 2);
    for (int c = 0; c < 4; c++) {
        const double dx = (c & 1 ? 0.5 : -0.5) * r.Width, dy = (c & 2 ? 0.5 : -0.5) * r.Height;
        const double cx = g_grabCenter.X + dx * cos(a) - dy * sin(a), cy = g_grabCenter.Y + dx * sin(a) + dy * cos(a);
        if (fabs(x - cx) > S(8) || fabs(y - cy) > S(8)) continue;
        g_grabDist = std::max(1.0, hypot(x - (double)g_grabCenter.X, y - (double)g_grabCenter.Y));
        g_grabSize = it->size;
        g_grabW = it->w;
        g_grabHalf = PointF(r.Width / 2, r.Height / 2);
        g_guideX = g_guideY = -1;
        g_resizing = true;
        SetCapture(h);
        return true;
    }
    return false;
}

void DoResize(int x, int y, bool snap) {
    Item* it = Sel();
    if (!it) return;
    g_guideX = g_guideY = -1;
    double textScale = 0;
    // shortcut: rotated items do not snap while resizing.
    if (snap && it->rot == 0) {
        Graphics g(g_panel);
        std::vector<float> xs, ys;
        SnapLines(g, *it, xs, ys);
        const float reach = (float)S(10);
        float gx = -1, gy = -1;
        if (IsText(*it)) {
            // Text scales as a whole, so only the closer of the two edges can land on a line.
            const double f = hypot(x - (double)g_grabCenter.X, y - (double)g_grabCenter.Y) / g_grabDist;
            const float sideX = x < g_grabCenter.X ? -1.0f : 1.0f, sideY = y < g_grabCenter.Y ? -1.0f : 1.0f;
            const float ex = g_grabCenter.X + sideX * (float)(g_grabHalf.X * f);
            const float ey = g_grabCenter.Y + sideY * (float)(g_grabHalf.Y * f);
            const float sx = SnapAxis(ex, 0, xs, reach, gx), sy = SnapAxis(ey, 0, ys, reach, gy);
            if (gx >= 0 && (gy < 0 || std::fabs(sx) <= std::fabs(sy))) {
                textScale = std::fabs(gx - g_grabCenter.X) / std::max(1.0f, g_grabHalf.X);
                g_guideX = gx;
            } else if (gy >= 0) {
                textScale = std::fabs(gy - g_grabCenter.Y) / std::max(1.0f, g_grabHalf.Y);
                g_guideY = gy;
            }
        } else {
            x += (int)std::lround(SnapAxis((float)x, 0, xs, reach, g_guideX));
            y += (int)std::lround(SnapAxis((float)y, 0, ys, reach, g_guideY));
        }
    }
    const double dx = x - (double)g_grabCenter.X, dy = y - (double)g_grabCenter.Y;
    if (IsText(*it)) {
        const double f = textScale > 0 ? textScale : hypot(dx, dy) / g_grabDist;
        it->size = Clampd(g_grabSize * f, 0.005, 0.5);
        if (g_grabW > 0) it->w = Clampd(g_grabW * f, 0.05, 1);
    } else {
        SIZE p = PanelSize();
        const double a = -it->rot * 3.14159265358979 / 180;
        it->w = Clampd(2 * fabs(dx * cos(a) - dy * sin(a)) / p.cx, 0.02, 1);
        it->h = Clampd(2 * fabs(dx * sin(a) + dy * cos(a)) / p.cy, 0.02, 1);
    }
    SyncControls();
    Repaint();
}

struct Eased {
    std::wstring id;
    double x, y, w, h, size, rot;
};
std::vector<Eased> g_eased;
ULONGLONG g_easedTick = 0;

void PaintEased(Graphics& g) {
    KeepInView();
    const ULONGLONG now = GetTickCount64();
    const double k = 1 - exp(-(double)std::min<ULONGLONG>(now - g_easedTick, 32) / 45.0);
    g_easedTick = now;
    const bool snap = g_drag || g_resizing || !MotionOn();
    bool moving = false;
    std::vector<Eased> target;
    g_eased.resize(g_items.size());
    for (size_t i = 0; i < g_items.size(); i++) {
        Item& it = g_items[i];
        const Eased to{std::to_wstring(it.kind) + it.file + it.text + it.match, it.x, it.y, it.w, it.h, it.size, it.rot};
        target.push_back(to);
        Eased& at = g_eased[i];
        if (snap || at.id != to.id) {
            at = to;
            continue;
        }
        auto ease = [&](double& value, double goal, double close) {
            if (fabs(goal - value) <= close) {
                value = goal;
            } else {
                value += (goal - value) * k;
                moving = true;
            }
        };
        if (to.rot - at.rot > 180) at.rot += 360;
        if (at.rot - to.rot > 180) at.rot -= 360;
        ease(at.x, to.x, 0.0005);
        ease(at.y, to.y, 0.0005);
        ease(at.w, to.w, 0.0005);
        ease(at.h, to.h, 0.0005);
        ease(at.size, to.size, 0.0002);
        ease(at.rot, to.rot, 0.1);
        it.x = at.x, it.y = at.y, it.w = at.w, it.h = at.h, it.size = at.size, it.rot = at.rot;
    }
    PaintPreview(g);
    for (size_t i = 0; i < g_items.size(); i++) {
        Item& it = g_items[i];
        const Eased& to = target[i];
        it.x = to.x, it.y = to.y, it.w = to.w, it.h = to.h, it.size = to.size, it.rot = to.rot;
    }
    if (moving) SetTimer(g_panel, 2, 15, nullptr);
    else KillTimer(g_panel, 2);
}

LRESULT CALLBACK PanelProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    int x = (short)LOWORD(l), y = (short)HIWORD(l);
    switch (m) {
        case WM_ERASEBKGND: return 1;
        case WM_TIMER:
            if (IsIconic(g_form)) return 0;
            if (w == 2) {
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if (!g_drag && !g_resizing && LoadLockParts()) {
                ShowClockSliders();
                RefreshParts();
            }
            RefreshShots();
            for (auto& it : g_items) {
                if (it.kind == kText && (it.text.rfind(L"{lyrics}", 0) == 0 || it.text.rfind(L"{spotify}", 0) == 0 ||
                                         (it.text.rfind(L"{viz}", 0) == 0 && viz::Parse(it.retro).mode == viz::kAlbum))) {
                    PollSong();
                    break;
                }
            }
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            {
                Bitmap buffer(std::max(1L, rc.right), std::max(1L, rc.bottom), PixelFormat32bppPARGB);
                Graphics bg(&buffer);
                PaintEased(bg);
                Graphics g(dc);
                g.DrawImage(&buffer, 0, 0);
            }
            EndPaint(h, &ps);
            return 0;
        }
        case WM_RBUTTONUP:
            RetroColorMenu(h, x, y);
            return 0;
        case WM_LBUTTONDOWN: {
            SetFocus(h);
            if (StartResize(h, x, y)) return 0;
            int hit = ItemAt(x, y);
            if (hit < 0) {
                Graphics g(h);
                for (PCWSTR match : kStandIns) {
                    if (StandInListed(match)) continue;
                    const Item ghost = NewElement(match);
                    if (!ItemRect(g, ghost).Contains((float)x, (float)y)) continue;
                    g_items.push_back(ghost);
                    hit = g_sel = (int)g_items.size() - 1;
                    Changed();
                    break;
                }
                if (hit < 0) return 0;
            }
            if (hit != g_sel) Select(hit);
            SIZE p = PanelSize();
            g_drag = true;
            g_guideX = g_guideY = -1;
            g_dx = x - g_items[hit].x * p.cx;
            g_dy = y - g_items[hit].y * p.cy;
            SetCapture(h);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (GetFocus() != h && GetForegroundWindow() == g_form) SetFocus(h);
            if (g_resizing) {
                DoResize(x, y, (w & MK_SHIFT) != 0);
            } else if (g_drag && Sel()) {
                SIZE p = PanelSize();
                Sel()->x = Clampd((x - g_dx) / p.cx, 0, 1);
                Sel()->y = Clampd((y - g_dy) / p.cy, 0, 1);
                Sel()->moved = true;
                g_guideX = g_guideY = -1;
                if (w & MK_SHIFT) SnapDrag(*Sel());
                UpdateHint();
                Repaint();
            }
            if (g_resizing || g_drag) UpdateWindow(h);
            return 0;
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(h, &pt);
            SetCursor(LoadCursorW(nullptr, g_drag || ItemAt(pt.x, pt.y) >= 0 ? IDC_SIZEALL : IDC_ARROW));
            return TRUE;
        }
        case WM_CAPTURECHANGED:
            if (g_resizing || g_drag) {
                g_resizing = g_drag = false;
                AutoSave();
            }
            return 0;
        case WM_LBUTTONUP:
            if (g_resizing) {
                g_resizing = false;
                ReleaseCapture();
                AutoSave();
            } else if (g_drag) {
                g_drag = false;
                ReleaseCapture();
                Repaint();
                AutoSave();
            }
            return 0;
        case WM_MOUSEWHEEL: {
            POINT pt{x, y};
            ScreenToClient(h, &pt);
            int hit = ItemAt(pt.x, pt.y);
            if (hit >= 0 && hit != g_sel) Select(hit);
            Item* it = Sel();
            if (!it) return 0;
            bool up = GET_WHEEL_DELTA_WPARAM(w) > 0;
            if (GET_KEYSTATE_WPARAM(w) & MK_CONTROL) {
                it->rot += up ? 5 : -5;
                if (it->rot > 180) it->rot -= 360;
                if (it->rot < -180) it->rot += 360;
            } else {
                double f = up ? 1.05 : 1 / 1.05;
                if (IsText(*it)) {
                    it->size = Clampd(it->size * f, 0.005, 0.5);
                    if (it->w > 0) it->w = Clampd(it->w * f, 0.05, 1);
                } else {
                    it->w = Clampd(it->w * f, 0.05, 1);
                    it->h = Clampd(it->h * f, 0.05, 1);
                }
            }
            SyncControls();
            Repaint();
            AutoSave();
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

void OpenEditor() {
    if (g_form) {
        ShowWindow(g_form, SW_RESTORE);
        SetForegroundWindow(GetLastActivePopup(g_form));
        return;
    }
    g_wallRead = false;
    LoadClock();
    g_partsRead = {};
    LoadLockParts();
    ImportConfig();
    CleanCopies();
    LoadTheme();
    g_form = CreateWindowExW(WS_EX_COMPOSITED, kFormClass, L"Place Lock Screen Widgets",
                             WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN,
                             0, 0, S(1100), S(680), nullptr, nullptr, Instance(), nullptr);
    if (!g_form) return;
    SendMessageW(g_form, WM_SETICON, ICON_SMALL, (LPARAM)g_icon);
    SendMessageW(g_form, WM_SETICON, ICON_BIG, (LPARAM)g_bigIcon);
    CreateControls();
    RefreshList();
    SyncControls();
    Record();
    UpdateUndoButtons();
    g_eased.clear();
    ShowWindow(g_form, SW_SHOW);
    SetForegroundWindow(g_form);
    SetTimer(g_panel, 1, 250, nullptr);
}


HICON MakeIcon(int size) {
    static const PointF outline[] = {
        {8, 64}, {8, 64}, {220, 64}, {220, 64}, {220, 64}, {220, 73},
        {220, 73}, {175, 77}, {148, 88}, {148, 130}, {148, 130}, {149, 447},
        {149, 447}, {149, 447}, {296, 100}, {296, 100}, {296, 100}, {309, 100},
        {309, 100}, {309, 100}, {453, 428}, {453, 428}, {453, 428}, {458, 440},
        {458, 440}, {458, 440}, {460, 130}, {460, 130}, {459, 90}, {437, 77},
        {392, 73}, {392, 73}, {392, 64}, {392, 64}, {392, 64}, {538, 64},
        {538, 64}, {538, 64}, {538, 73}, {538, 73}, {492, 77}, {473, 90},
        {473, 130}, {473, 130}, {470, 440}, {470, 440}, {471, 470}, {495, 482},
        {538, 483}, {538, 483}, {538, 492}, {538, 492}, {538, 492}, {392, 492},
        {392, 492}, {392, 492}, {268, 195}, {268, 195}, {268, 195}, {160, 468},
        {160, 468}, {160, 468}, {150, 492}, {150, 492}, {150, 492}, {8, 492},
        {8, 492}, {8, 492}, {8, 483}, {8, 483}, {55, 480}, {79, 470},
        {80, 435}, {80, 435}, {78, 125}, {78, 125}, {77, 88}, {55, 76},
        {8, 73}, {8, 73}, {8, 64}, {8, 64}};
    Bitmap bmp(size, size, PixelFormat32bppARGB);
    {
        Graphics g(&bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        GraphicsPath tile;
        RoundPath(tile, RectF(0, 0, (REAL)size, (REAL)size), size * 0.18f);
        SolidBrush cream(Color(255, 213, 203, 173)), ink(Color(255, 36, 32, 22));
        g.FillPath(&cream, &tile);
        const REAL k = size * 0.84f / 530;
        g.TranslateTransform(size / 2.0f, size / 2.0f);
        g.ScaleTransform(k, k);
        g.TranslateTransform(-273, -278);
        GraphicsPath letter;
        letter.AddBeziers(outline, ARRAYSIZE(outline));
        g.FillPath(&ink, &letter);
        if (size < 48) {
            Pen bold(Color(255, 36, 32, 22), 0.5f / k);
            bold.SetLineJoin(LineJoinRound);
            g.DrawPath(&bold, &letter);
        }
    }
    HICON icon = nullptr;
    bmp.GetHICON(&icon);
    return icon;
}

NOTIFYICONDATAW TrayData() {
    NOTIFYICONDATAW n{};
    n.cbSize = sizeof(n);
    n.hWnd = g_tray;
    n.uID = 1;
    n.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    n.uCallbackMessage = kTrayMsg;
    n.hIcon = g_icon;
    lstrcpynW(n.szTip, L"Lock screen widgets", ARRAYSIZE(n.szTip));
    return n;
}

void AddTrayIcon() {
    NOTIFYICONDATAW n = TrayData();
    Shell_NotifyIconW(NIM_ADD, &n);
}

BOOL CALLBACK CloseOthers(HWND h, LPARAM) {
    if (h != g_tray && h != g_shotWindow && IsWindowVisible(h)) PostMessageW(h, WM_CLOSE, 0, 0);
    return TRUE;
}

LRESULT CALLBACK TrayProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == kTrayMsg) {
        if (l == WM_LBUTTONUP) {
            OpenEditor();
        } else if (l == WM_RBUTTONUP) {
            HMENU menu = CreatePopupMenu();
            AppendMenuW(menu, MF_STRING, 1, L"Edit widgets");
            AppendMenuW(menu, MF_STRING, 2, L"Open content folder");
            AppendMenuW(menu, MF_STRING, 3, L"Lock now");
            POINT pt;
            GetCursorPos(&pt);
            SetForegroundWindow(h);
            int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, h, nullptr);
            DestroyMenu(menu);
            if (cmd == 1) OpenEditor();
            else if (cmd == 2) {
                EnsureContentDir();
                ShellExecuteW(nullptr, L"open", ContentDir().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            else if (cmd == 3) LockWorkStation();
        }
        return 0;
    }
    if (m == kQuitMsg) {
        EnumThreadWindows(GetCurrentThreadId(), CloseOthers, 0);
        PostQuitMessage(0);
        return 0;
    }
    if (g_taskbarCreated && m == g_taskbarCreated) AddTrayIcon();
    return DefWindowProcW(h, m, w, l);
}

void RegisterClassSimple(PCWSTR name, WNDPROC proc, HBRUSH bg) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = Instance();
    wc.lpszClassName = name;
    wc.hbrBackground = bg;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
}

DWORD WINAPI ThreadProc(LPVOID) {
    DWORD pid = 0;
    while (!pid) {
        HWND shell = GetShellWindow();
        if (shell) GetWindowThreadProcessId(shell, &pid);
        else if (WaitForSingleObject(g_stop, 500) != WAIT_TIMEOUT) return 0;
    }
    if (pid != GetCurrentProcessId()) return 0;

    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    GdiplusStartupInput input;
    ULONG_PTR token = 0;
    GdiplusStartup(&token, &input, nullptr);
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES | ICC_UPDOWN_CLASS | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    HDC dc = GetDC(nullptr);
    g_dpi = GetDeviceCaps(dc, LOGPIXELSX) / 96.0;
    ReleaseDC(nullptr, dc);
    g_screenDpi = g_dpi;
    const RECT fit = WorkArea();
    g_dpi = std::min({g_dpi, (fit.right - fit.left - 30) / 1100.0, (fit.bottom - fit.top - 50) / 680.0});
    g_font = CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");

    RegisterClassSimple(kFormClass, FormProc, GetSysColorBrush(COLOR_BTNFACE));
    RegisterClassSimple(kPanelClass, PanelProc, nullptr);
    RegisterClassSimple(kDlgClass, DlgProc, GetSysColorBrush(COLOR_BTNFACE));
    RegisterClassSimple(kTrayClass, TrayProc, nullptr);

    EnsureContentDir();
    if (!PathFileExistsW(CfgFile().c_str()) && !PathFileExistsW(g_settings.contentPath.c_str())) {
        WriteUtf8(CfgFile(), L"# Lock screen widgets. Written by the Windhawk tray editor.\r\n");
    }
    GrantRead(g_settings.contentPath);
    GrantRead(CfgFile());
    g_icon = MakeIcon(GetSystemMetrics(SM_CXSMICON));
    g_bigIcon = MakeIcon(GetSystemMetrics(SM_CXICON));
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_tray = CreateWindowExW(0, kTrayClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, Instance(), nullptr);
    if (g_tray) {
        AddTrayIcon();
        SyncScripts();
        SetTimer(g_tray, 77, 5000, ScriptTick);
        if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT) PostQuitMessage(0);
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (g_form && msg.message == WM_KEYDOWN && (msg.wParam == 'Z' || msg.wParam == 'Y') &&
                (msg.hwnd == g_form || IsChild(g_form, msg.hwnd)) && GetKeyState(VK_CONTROL) < 0 &&
                GetKeyState(VK_MENU) >= 0) {
                WCHAR cls[16] = L"";
                GetClassNameW(msg.hwnd, cls, 16);
                if (_wcsicmp(cls, L"Edit")) {
                    StepHistory(msg.wParam == 'Y' || GetKeyState(VK_SHIFT) < 0 ? 1 : -1);
                    continue;
                }
            }
            if (g_form && IsDialogMessageW(g_form, &msg)) continue;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        StopScripts();
        NOTIFYICONDATAW n = TrayData();
        Shell_NotifyIconW(NIM_DELETE, &n);
        if (g_form) DestroyWindow(g_form);
        CloseShots();
        DestroyWindow(g_tray);
        g_tray = nullptr;
    }

    g_items.clear();
    g_song.reset();
    g_wall.reset();
    FreeTheme();
    for (PCWSTR c : {kFormClass, kPanelClass, kDlgClass, kTrayClass}) UnregisterClassW(c, Instance());
    DestroyIcon(g_icon);
    DestroyIcon(g_bigIcon);
    DeleteObject(g_font);
    GdiplusShutdown(token);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

bool Start() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return false;
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Stop() {
    if (g_thread) {
        SetEvent(g_stop);
        while (WaitForSingleObject(g_thread, 200) == WAIT_TIMEOUT) {
            if (g_tray) PostMessageW(g_tray, kQuitMsg, 0, 0);
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stop) CloseHandle(g_stop);
    g_stop = nullptr;
}

}

bool IsExplorerProcess() {
    WCHAR path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR name = wcsrchr(path, L'\\');
    return name && !_wcsicmp(name + 1, L"explorer.exe");
}


BOOL Wh_ModInit() {
    if (IsExplorerProcess()) {
        LoadSettings();
        return ed::Start();
    }
    DiagLog(L"Custom Lock Screen Widget initializing...");
    LoadSettings();
    DiagLog(L"Content path: %s", g_settings.contentPath.c_str());

    g_runOnUiThreadMessage = RegisterWindowMessageW(L"Windhawk_CustomLockScreenWidget_RunOnUiThread_v2");
    if (!g_runOnUiThreadMessage) return FALSE;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WINAPI TeardownOnUiThread(PVOID) {
    SetWidgetsHidden(false);
    RemoveAllWidgets();
    RevertElements();
    g_specs.clear();
    g_lockRootGrid = nullptr;

    HHOOK hook = g_getMessageHook.exchange(nullptr);
    if (hook) UnhookWindowsHookEx(hook);
}

void Wh_ModUninit() {
    if (IsExplorerProcess()) {
        ed::Stop();
        return;
    }
    DiagLog(L"Custom Lock Screen Widget uninitializing...");

    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    HWND window = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (window && hook && IsWindow(window)) {
        if (!RunOnUiThread(window, TeardownOnUiThread, nullptr)) {
            HHOOK remaining = g_getMessageHook.exchange(nullptr);
            if (remaining) UnhookWindowsHookEx(remaining);
        }
    } else if (hook) {
        g_getMessageHook = nullptr;
        UnhookWindowsHookEx(hook);
    }

    g_coreWindow = nullptr;
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void WINAPI RebuildOnUiThread(PVOID) {
    RebuildEverything();
}

void Wh_ModSettingsChanged() {
    if (IsExplorerProcess()) {
        ed::Stop();
        LoadSettings();
        ed::Start();
        return;
    }
    DiagLog(L"Settings changed.");
    HWND window = g_coreWindow.load();
    if (window && IsWindow(window) && RunOnUiThread(window, RebuildOnUiThread, nullptr)) {
        return;
    }
    g_settingsDirty = true;
}