# Lysview Dual D05

**[Install D05 or SensusCarPlay Clean Map CM1 through Homebrew](https://github.com/armaganozturk2/Volvo-Sensus-Apps)** · [Türkçe kurulum](https://github.com/armaganozturk2/Volvo-Sensus-Apps/blob/main/docs/TR.md)

In **Homebrew → Repositories → Add repository**, enter `armaganozturk2/Volvo-Sensus-Apps`. Choose **Lysview 2.0.2-D05** or **SensusCarPlay 1.0.17-beta-cm1**. The shared catalogue includes our XC60 observations, CM1 Mac tests and [credits to klusekP, Zephyre195 and the community](https://github.com/armaganozturk2/Volvo-Sensus-Apps#credits-and-source).

**Full-screen Apple CarPlay and instrument cluster navigation for Volvo Sensus**

![Experimental](https://img.shields.io/badge/D05-experimental-b45309) ![Tested hardware](https://img.shields.io/badge/tested_on-IHU_3.2-245681) ![Connection](https://img.shields.io/badge/CarPlay-wired_only-176b51)

**Original Lysview by [Zephyre195](https://github.com/Zephyre195/lysviewv2.0).** D05 is an independent adaptation of Lysview 2.0.2 by **Armağan Öztürk**, developed with assistance from ChatGPT. It uses [aaayd’s Homebrew](https://github.com/aaayd/SPAppstore) for installation and builds on the work of the [Sensus community](#credits).

![Google Maps on the centre display and instrument cluster of my XC60](docs/D05-Google-Maps.png)

**[Download D05 for Homebrew · VBF, 1.86 MiB](https://github.com/armaganozturk2/lysviewv2.0/releases/download/v2.0.2-D05/Lysview_v2.0.2-D05.vbf)** · [Release notes](https://github.com/armaganozturk2/lysviewv2.0/releases/tag/v2.0.2-D05) · [SHA256SUMS](https://github.com/armaganozturk2/lysviewv2.0/releases/download/v2.0.2-D05/SHA256SUMS) · [D05 source ZIP with notices](https://github.com/armaganozturk2/lysviewv2.0/archive/refs/heads/d05.zip)

> [!IMPORTANT]
> **iPhone and USB data cable required.** D05 supports wired Apple CarPlay only. It does not include Android Auto, wireless CarPlay or a way to activate CarPlay on an unsupported car. The VBF above is the installer. **Code → Download ZIP** gives you the source files.
>
> This is an independent pre-release tested on **one 2021 XC60 B5 with Sensus IHU 3.2**. Please read the [known issues](#known-issues) before installing.

> [!WARNING]
> **Install and use entirely at your own risk.** Unofficial software can cause crashes, loss of display or camera functionality, unexpected restarts or permanent damage to the head unit. Recovery is not guaranteed. You are responsible for deciding whether to proceed and for the consequences of your use.
>
> This software comes without warranty. To the fullest extent permitted by applicable law, the authors and contributors accept no liability for damage, data loss, repair costs or other consequences arising from its use.
>
> Park safely before installing, configuring or troubleshooting. Never rely on an affected display or camera. Follow the vehicle’s safety instructions and local law.

[History](#project-history) · [Vehicle tests](#vehicle-tests) · [Requirements](#requirements) · [Hotspot](#internet-and-hotspot) · [Homebrew](#homebrew) · [Install D05](#install-d05) · [CarPlay](#wired-carplay) · [Wheel map](#wheel-map) · [Settings](#settings) · [Troubleshooting](#known-issues) · [Rollback](#rollback) · [Development](#development) · [FAQ](#faq) · [Credits](#credits) · [Licences](#licences)

## Project history

I wanted to keep the iPhone map behind the wheel while using full-screen CarPlay on the centre display. **Zephyre195’s original 2.0.2 already supported both displays.** I chose that version because the subsequent 2.1.0 release no longer offered the same iPhone cluster feature.

After seeing pink and green artefacts when the reversing camera closed, I began investigating frame handling and decoder shutdown. D05 preserves the original dual-display design, changes how interruptions are handled and simplifies the iPhone dashboard. I shared the changes and vehicle observations in [upstream pull request #12](https://github.com/Zephyre195/lysviewv2.0/pull/12). That submission does not imply upstream approval.

| Version | Author and role | Browse |
|---|---|---|
| Homebrew 1.2.2 | aaayd · application manager used for the test | [Release](https://github.com/aaayd/SPAppstore/releases/tag/1.2.2) |
| Lysview 2.0.2 | Zephyre195 · original D05 base | [Original source in this fork](https://github.com/armaganozturk2/lysviewv2.0/tree/517243def330949964a091ffeaaa52421f356426) |
| Lysview 2.1.0 | Zephyre195 · separate upstream development | [Preserved source](https://github.com/armaganozturk2/lysviewv2.0/tree/47c8f37410bbb2e68e4398b6ed1ef22e6170e6b8) |
| Dual D04 | Armağan Öztürk · earlier review build with a shutdown regression | [Source for comparison](https://github.com/armaganozturk2/lysviewv2.0/tree/lysview-dual-d04) |
| **Dual D05** | **Armağan Öztürk · current experimental adaptation** | [Tagged source](https://github.com/armaganozturk2/lysviewv2.0/tree/v2.0.2-D05) · [Changes from 2.0.2](https://github.com/armaganozturk2/lysviewv2.0/compare/517243d...v2.0.2-D05) |

[Original releases](https://github.com/Zephyre195/lysviewv2.0/releases) · [Preserved main branch](https://github.com/armaganozturk2/lysviewv2.0/tree/main) · [Earlier D04 discussion](https://github.com/Zephyre195/lysviewv2.0/pull/11)

## Vehicle tests

On 29 December 2026 I installed D05 through Homebrew 1.2.2 on my 2021 Volvo XC60 B5, Sensus IHU 3.2. I used a wired iPhone and the existing head unit without an additional CarPlay module.

| In-car observation | Result |
|---|---|
| Installation and full-screen Apple CarPlay | Worked |
| Google Maps, Apple Maps and Waze | Each displayed navigation on both screens |
| Reverse to Drive | No visible corruption on the observed transition |
| Physical Home button | First press left the tile black. A later press worked |
| Long-term use and other cars | Unverified |

The photographs are successive frames from my own recordings. I masked location labels and mileage. The “vehicle untested” label was compiled into D05 before this first test.

<details>
<summary><strong>View the installed D05 version, Apple Maps and Waze</strong></summary>

![D05 status before connecting the iPhone](docs/D05-Status.png)

![Apple Maps on both displays](docs/D05-Apple-Maps.png)

![Selecting Waze and viewing the centre display and instrument cluster](docs/D05-Waze.png)

</details>

## Requirements

- Volvo Sensus with an IHU 3.2 and working factory-enabled Apple CarPlay. Model year alone does not establish compatibility.
- An iPhone with Siri and CarPlay enabled, plus a reliable USB **data** cable. A charge-only cable cannot carry CarPlay.
- A computer to download the file, a FAT32 USB stick and working Homebrew for the tested installation method.

D05 does not support IHU 3.0 or Android Automotive / Google built-in. IHU 3.1, other head unit configurations and wireless adapters remain unverified. For other options, see [original Lysview](https://github.com/Zephyre195/lysviewv2.0) and [Android Auto+](https://github.com/aaayd/SPAppstore-Repo).

## Internet and hotspot

| Task | Connection needed |
|---|---|
| Download Homebrew or D05 from GitHub | Internet on the computer |
| Browse Homebrew repositories, check updates or download apps online | Internet on Sensus |
| Install an already downloaded D05 VBF through Homebrew USB | No internet required |
| Connect wired CarPlay | USB data cable. No hotspot required |
| Live traffic, online searches or streaming music | Normally mobile data on the iPhone |

### Connect Sensus to an iPhone hotspot

Skip this if Sensus is already online or you only need the offline USB installer. A hotspot gives Sensus internet access. It does not make CarPlay wireless.

1. Enable mobile data on your iPhone. Open **Settings → Personal Hotspot** and switch on **Allow Others to Join**.
2. Keep that screen open and note the Wi-Fi password.
3. On Sensus, pull down the top view. Open **Settings → Communication → Wi-Fi** and enable Wi-Fi.
4. Choose your iPhone’s network, enter the password and wait for the connection.
5. Open Homebrew and refresh the repository list. Once online tasks are complete, you can turn off the hotspot.

If the network is missing, check mobile coverage and tethering support. Try **Maximise Compatibility** if available. If Homebrew offers **Allow internet access**, read the prompt first. It changes outgoing permissions for the whole head unit. The offline USB method does not require that permission.

[Apple hotspot guide](https://support.apple.com/en-gb/111785) · [Homebrew network notes](https://github.com/aaayd/SPAppstore/blob/1.2.2/docs/network-requirements.md)

## Homebrew

[Homebrew by aaayd](https://github.com/aaayd/SPAppstore) manages applications on Volvo Sensus. It is unrelated to the macOS package manager. A VBF is a Volvo Binary Format container. Homebrew and D05 are separate applications with separate VBF files.

**Already have Homebrew?** Go straight to [Install D05](#install-d05).

For a first installation, check [aaayd’s installation guide](https://github.com/aaayd/SPAppstore/blob/1.2.2/docs/car-install.md) and the [Homebrew releases](https://github.com/aaayd/SPAppstore/releases) for your hardware. I used [Homebrew 1.2.2](https://github.com/aaayd/SPAppstore/releases/tag/1.2.2).

1. Choose the initial Homebrew installer for your unit. Update and rescue packages serve different purposes.
2. Verify the developer’s checksum and prepare a FAT32 stick as described in that release.
3. Follow aaayd’s instructions for the initial software update and shutdown cycle. Verify that Homebrew opens from the Sensus applications menu.

The initial Homebrew procedure may involve a Gracenote prompt and a 4–5 minute wait. **Do not repeat that procedure when installing D05 through Homebrew.**

## Install D05

**Online installation** — Add [Volvo Sensus Apps](https://github.com/armaganozturk2/Volvo-Sensus-Apps) in Homebrew and select **Lysview 2.0.2-D05**. If you already have Lysview from another repository, select **Volvo Sensus Apps** beside the app and confirm the version before switching. The historical catalogue in this source repository still lists the original builds.

**USB installation** — Follow the steps below using the [D05 release](https://github.com/armaganozturk2/lysviewv2.0/releases/tag/v2.0.2-D05).

### 1. Check the file

[Download Lysview_v2.0.2-D05.vbf](https://github.com/armaganozturk2/lysviewv2.0/releases/download/v2.0.2-D05/Lysview_v2.0.2-D05.vbf) · 1,946,418 bytes

Expected SHA-256

```text
761bad407892db764094d9693fc212ce531a426f55178860d61b7a11fcdb446c
```

<details>
<summary>Verify on macOS, Windows or Linux</summary>

**macOS**
```bash
shasum -a 256 ~/Downloads/Lysview_v2.0.2-D05.vbf
```

**Windows PowerShell**
```powershell
Get-FileHash "$HOME\Downloads\Lysview_v2.0.2-D05.vbf" -Algorithm SHA256
```

**Linux**
```bash
sha256sum ~/Downloads/Lysview_v2.0.2-D05.vbf
```

</details>

If the digest differs, stop. Do not install that copy.

### 2. Check the existing application

D05 uses package ID `0x000000B9`, display name **Lysview Dual 2.0.2-D05** and application code **15**. The tested starting point was Homebrew-managed Lysview 2.0.2. If Homebrew identifies it correctly and offers **Update**, keep the existing installation in place.

| Existing build | Code | Compared with D05 |
|---|---:|---|
| Original 2.0.2 | 13 | Lower |
| Original 2.1.0 | 14 | Lower |
| D04 or Shrimpwoo 2.1.1 | 15 | Same |
| Shrimpwoo 2.1.7 | 21 | Higher |

Only the first path was tested. Code ordering alone does not establish compatibility. A prior installation made directly through the vehicle’s own updater may be unmanaged by Homebrew.

> [!CAUTION]
> **QwenPlay shares Lysview’s application ID.** Stop if Homebrew identifies another app, a conflict or an unexpected downgrade. Do not run Phone View, CarPlay Full, Lysview CarPlay, Android Auto+ or another competing display app alongside D05.

### 3. Install through Homebrew USB

1. Create a folder called `Lysview` on a FAT32 USB stick. Copy the file to `Lysview/Lysview_v2.0.2-D05.vbf`. Keeping it in a folder helps avoid automatic detection by the vehicle updater.
2. Eject the stick safely. Park the car, apply the parking brake, unplug the iPhone and close any competing applications.
3. Insert the stick. Open **Homebrew → Repositories → Install from USB → Lysview**.
4. Select the VBF and verify the application and version. Choose **Install** or **Update** as appropriate.
5. Wait for confirmation before removing the stick. Open Lysview and check **Settings → Status** for D05.

Homebrew USB installation normally needs no restart or five-minute wait. Cancel any Gracenote prompt during this step. Direct installation without Homebrew uses a different update mechanism and has not been tested with D05.

## Wired CarPlay

1. Open **Lysview → Open full view** if needed. Go to **Settings → iPhone → Picture size → Full view**.
2. Return to the dashboard and connect the iPhone with a USB data cable. Where there are two ports, use the CarPlay port with the white surround.
3. Accept the iPhone prompts and open CarPlay through Lysview. If it opens small, unplug and reconnect the phone with Lysview running.
4. Press the physical Home button to leave full view. See the [first-press issue](#known-issues) below.

## Wheel map

1. First display the Volvo navigation map in the instrument cluster.
2. Open **Lysview → Settings → Wheel** and switch on **iPhone’s map**.
3. Choose **Map and turn**, **Map** or **Next turn**. Available details depend on the navigation app.
4. Start with **Decoded by → Processor**. Unplug and reconnect the iPhone.
5. Open Apple Maps, Google Maps or Waze. Start a route and check both displays while parked.

Processor decoding leaves the video chip available for the centre display. If the cluster stutters, try **Video chip** and reconnect. Neither setting has been shown to be more stable on every unit. Turn off **iPhone’s map** to return to the vehicle’s own navigation layer. Reconnect if needed.

## Settings

| Tab | What to look for |
|---|---|
| Look | Follow the car’s appearance or select Light or Dark. Choose an accent colour. |
| Status | Check iPhone connectivity, the wheel map layer, redraw requests since launch and the build name. |
| iPhone | Check picture size, phone connection and live CarPlay status. |
| Wheel | Select the map layout, decoder and optional miles and mpg display. |
| Car | Check vehicle information and the dashboard image. |

Before selecting **Set** for doors, windows and tyres, verify the vehicle’s condition and close the doors and windows. Always use the vehicle’s original warnings and tyre pressure monitoring system.

<details>
<summary>Use your own vehicle image</summary>

This inherited feature has not been tested in my car. Use a front-facing PNG you have permission to use, with a transparent background and proportions matching the original artwork. From the D05 source directory, run the following in a Python environment.

```bash
python -m pip install numpy pillow
python art/car.py my-car.png Lysview
```

Copy the generated `Lysview` folder containing `car.png` and `car-day.png` to a USB stick. Insert it with Lysview open and CarPlay inactive. Replacements may appear on the next launch. The importer skips files over 4 MiB and may skip replacements of exactly the same size.

</details>

## Known issues

**Physical Home button.** Shortly after the first connection, pressing Home left the Lysview tile black. Opening Lysview from the Sensus applications menu restored the dashboard. The second press worked a minute or two later. The cause remains open.

![Black tile after pressing Home and the recovered dashboard](docs/D05-Home-return.png)

**Reversing camera.** The direct Reverse to Drive transition worked in the initial test. This does not establish that the original pink and green corruption is fixed. If a camera or essential display is unavailable, stop using the app and seek appropriate assistance.

| Symptom | Check while parked |
|---|---|
| iPhone charges but CarPlay does not start | Use a data cable and the correct USB port. Check Siri and CarPlay permissions. |
| Original small picture | Select Full view and reconnect with Lysview open. |
| Missing map | Check the vehicle’s map view, Wheel settings and Status page. Reconnect the phone. |
| Frozen map | Disable the iPhone map. If the problem persists, discontinue use. |
| Factory CarPlay tile goes black | The factory view can be unavailable while Lysview controls CarPlay. Use only one at a time. |
| USB file missing | Check FAT32, the folder and the .vbf extension. Open the folder inside Homebrew. |
| Online repositories unavailable | Check [internet and hotspot](#internet-and-hotspot). |

Sensus may reopen the last active application after startup. The full-screen change operates in memory. Restarting the head unit without Lysview clears that runtime change, while saved app preferences can persist. If a launch ends during the first minute, the startup safeguard can skip applying the larger size on the next launch. Camera, call and vehicle notifications should take priority. Automatic recovery is not guaranteed.

## Rollback

If Homebrew still opens and has retained the previous version, go to **Installed → Lysview → Versions**, choose the previous build and confirm. Check the app name before proceeding.

Homebrew can retain one previous app version without its saved data. Uninstalling or updating through a repository can remove it. This is not a head unit backup. Recovery after complete head unit failure has not been tested.

## Development

<details>
<summary><strong>How the original design works and what D05 changes</strong></summary>

The vehicle’s existing CarPlay application continues to communicate with the iPhone. Lysview checks compatibility with that application before changing the picture size in memory. It decodes H.264 video for the centre display and requests a separate navigation picture for the cluster. This design comes from the original project. See [CarPlay](view/carplay.c), [cluster integration](view/inside.c) and [video](view/video.c).

D05 adds session checks to reject stale callbacks and frames, validates NV12 dimensions, strides and buffer bounds, and protects frame reuse while readers are active. It refreshes both texture planes after interruptions and limits redraw requests when rendering stalls.

In D05 the decoder stops resubmitting buffers during shutdown, requests the Loaded state after Idle, releases buffers before waiting for completion and keeps state callbacks available during that transition. A failed shutdown blocks reopening. This addresses a D04 regression in the simulated component.

The package restores five dashboard images omitted in D04. To focus on iPhone use, I excluded the browser, weather, fuel station search, Lights game, Android Auto, separate Web.exe and Auto.exe processes and the optional CA bundle from the runtime package. Related upstream source and notices remain available.

| Measurement | Original 2.0.2 | Dual D05 |
|---|---:|---:|
| Application files | 127 | 95 |
| Main executable (bytes) | 770,048 | 925,696 |
| Application code | 13 | 15 |

No additional DLL imports were detected. The package has about 25% fewer files and a larger executable. No CPU, memory or startup improvement has been measured.

</details>

<details>
<summary><strong>Build from source and run checks</strong></summary>

The published VBF is ready to use. For a development build, use Git and Python in a virtual environment. The development setup used Python 3.13.1, Zig 0.14.1 and Pillow 13.0.0. An internet connection is needed to fetch dependencies.

```bash
git clone --branch d05 --single-branch https://github.com/armaganozturk2/lysviewv2.0.git
cd lysviewv2.0
python -m pip install -r build-requirements.txt
python tests/version_metadata.py
python tests/package_scope.py
python build.py
python build.py usb CC
```

The USB build produces `build/usb/Lysview_v2.0.2-D05.vbf`. For the exact original release snapshot, clone with `--branch v2.0.2-D05` instead. The default branch carries additional documentation and dated source notices. Local builds can differ from the published binary.

`31667039/CC` identifies the published transport package. CC is not a universal suffix for other vehicles. The native updater can compare transport identifiers shared by multiple community packages. Homebrew USB uses the application manifest for version management.

</details>

<details>
<summary><strong>Desktop test results from the D05 development run</strong></summary>

| Test | Result |
|---|---|
| Simulated OpenMAX shutdown | Original and D05 each 1,000/1,000 clean. D04 0/1,000 |
| Injected D05 failures | 6/6 handled |
| Synthetic reopen cycles | 100,000 passed |
| Threaded restarts | 1,000 passed |
| Virtual endurance | 15,552,000 events over 72 simulated hours |
| Separate lab scenarios | 1,000 simulated camera transitions and 800 USB reconnect cases |
| ARM build, package integrity and Homebrew reader | Passed |

See [source tests](tests/) and [vehicle observations](docs/D05.md). Separate lab counts are historical results. Synthetic checks do not establish compatibility with actual decoder hardware, the Qt runtime or other vehicles.

</details>

## FAQ

**Is D05 free?** Yes. I share it without charge. No subscription or external CarPlay module was needed in the tested car. See the [individual licences](#licences).

**Can I use Android Auto or wireless CarPlay?** D05 offers wired iPhone CarPlay only. It cannot activate factory CarPlay.

**Do I need a hotspot every time?** No. The USB installer works offline. Online navigation and streaming can use the phone’s data connection.

**Can music and the cluster map work together?** The separate map stream is designed to continue while a music app is open. Behaviour depends on the app and session.

**Does every Volvo work?** Only one configuration has been tested. I cannot guarantee compatibility, support or recovery.

**How can I report a problem?** Include the model, year, IHU, Homebrew version, iPhone, iOS, navigation app, decoder setting and steps to reproduce. Remove location details, VINs and personal information before sharing any recording.

## Credits

**[Zephyre195](https://github.com/Zephyre195/lysviewv2.0)** created Lysview, including the original dashboard, CarPlay integration and iPhone cluster functionality. **[aaayd](https://github.com/aaayd/SPAppstore)** created Homebrew and contributed foundational window, video, H.264, drawing and build infrastructure through SensusAuto, SensusMirror and related projects.

**[Support Zephyre195 directly on PayPal](https://paypal.me/Zephyre195)** · This is the original developer’s optional donation link. Payments go to Zephyre195. I do not collect donations through this fork.

**Armağan Öztürk** adapted D05, investigated interruptions, tested the build on the XC60 and documented the results. OpenAI ChatGPT assisted with development, debugging, testing and documentation. Original authors retain credit for their work.

<details>
<summary>Community contributors and related projects</summary>

The following credits include work on optional components and other upstream variants. Their inclusion here does not imply those features ship in D05.

- [nis057489](https://github.com/nis057489/Sensus-CarPlay-Core) — CarPlay Core and frame presentation.
- [carl0sra1n](https://github.com/carl0sra1n/CivicAltScreen), [mossyhub](https://github.com/mossyhub/openautolink) and [luka-dev](https://github.com/luka-dev/mib2q-carplay-rgi) — iPhone instrument cluster research.
- [Android Auto+ contributors](https://github.com/aaayd/SPAppstore-Repo), including Joker and AYastrebov — cluster integration.
- [mrmees](https://github.com/mrmees/openauto-prodigy), [open-android-auto](https://github.com/mrmees/open-android-auto) and [opencardev](https://github.com/opencardev/aasdk) — OpenAuto and aasdk.
- [kaamo5](https://github.com/kaamo5/lysviewv2.0), mazzarin, Salru13 and KxP — separate upstream IHU 3.0 work.
- [FFmpeg developers](https://ffmpeg.org/) and [Thomas Pornin](https://bearssl.org/) — video decoding and BearSSL respectively.
- [X119 and OpenIHU contributors](https://github.com/x119/OpenIHU), [Saki / sls13n](https://github.com/sls13n/sensus-capture) and [madboydwg](https://github.com/madboydwg/vbf-usb-pack) — SDK, Sensus research and VBF tooling.
- [Sean Barrett and contributors](https://github.com/nothings/stb), [Rasmus Andersson and contributors](https://rsms.me/inter/) and [Open-Meteo](https://open-meteo.com/) — stb_image, Inter and upstream weather data.

</details>

## Licences

The [original notices](NOTICE.txt) and [D05 changes and attribution](D05-NOTICES.md) accompany this source. Each component retains its own licence. The application licence does not impose a non-commercial restriction on the entire repository.

| Component | Terms |
|---|---|
| Lysview application and D05 changes to it | [GNU GPL v2](LICENSE) |
| FFmpeg H.264 decoder | [LGPL v2.1 or later](auto/third_party/ffmpeg/COPYING.LGPLv2.1) · [source](auto/third_party/ffmpeg/) |
| aaayd’s IHU tools | [PolyForm Noncommercial 1.0.0](ihu/LICENSE.md) |
| OpenIHU runtime and SDK | [MIT](ihu/openihu/LICENSE) |
| Separate Android Auto source | [GPL v3](auto/LICENSE) · [third-party notices](auto/THIRD-PARTY.md) |
| BearSSL in the optional source | [MIT](auto/third_party/bearssl/LICENSE.txt) |
| stb_image and Inter | Public domain and SIL Open Font License 1.1 respectively |
| Upstream Mozilla CA bundle and Open-Meteo data | [MPL 2.0](https://mozilla.org/MPL/2.0/) and [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) respectively |

Required Notice: Copyright (c) 2026 aaayd (https://github.com/aaayd)

This independent project is not affiliated with or endorsed by Volvo Cars, Apple, Google or the upstream developers. All trademarks belong to their owners. No official vehicle firmware, Apple CarPlay implementation or Qt runtime libraries are distributed in the D05 VBF.

*README adapted for D05 by Armağan Öztürk on 29 December 2026.*
