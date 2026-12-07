# Building and testing vw-mcp on Windows

The Windows code was written on a Mac and has **never been compiled or run on Windows**. This guide is for
the first person to do both. Expect a few compile errors on the first build; send them back as described in
[What to send back](#what-to-send-back).

## What you need

- Windows 10 or 11, x64
- **Visual Studio 2022** with the *Desktop development with C++* workload (toolset v143, a Windows 10/11 SDK)
- **Vectorworks 2027** (the version the plug-in targets; 2026 won't load it)
- **The Vectorworks 2027 Windows SDK**: `2027-NNA-eng-win-SDK-update-2.zip` (unzips to `SDKVW(893503)`)
- **Node.js 20 or later**, for the relay and the test commands below
- **git**, to get this repository on the `windows-port` branch

## 1. Put the SDK where the project looks for it

The project expects the SDK's folder (the one holding `SDKLib\`, with `SDKLib\LibWin\Release\VWSDK.lib`) at
`VectorworksSDK\SDK2027`, **next to** the repository folder:

```
C:\dev\
  vw-mcp\                  <- this repository
  VectorworksSDK\
    SDK2027\               <- the unzipped SDKVW(893503) folder, renamed
      SDKLib\
```

Somewhere else is fine too: set it in `plugin\Local.props` (not checked in):

```xml
<Project><PropertyGroup><VW_SDK_DIR>D:\SDKs\SDKVW(893503)</VW_SDK_DIR></PropertyGroup></Project>
```

## 2. Build

Open `plugin\vw-mcp.vcxproj` in Visual Studio 2022, pick **Release | x64**, and build (Ctrl+Shift+B).
From a *Developer PowerShell for VS 2022* instead:

```powershell
msbuild plugin\vw-mcp.vcxproj /p:Configuration=Release /p:Platform=x64
```

Output, in `build\2027\win\Release\`:

| File | What it is |
|---|---|
| `vw-mcp.vlb` | the plug-in |
| `vw-mcp.vwr` | its resources (menu and palette names). **Install it with the `.vlb`.** |
| `vw-mcp.pdb` | debug symbols. Don't install; keep it with the build, it's needed to read crash reports. |

## 3. Install

1. Quit Vectorworks.
2. Copy `vw-mcp.vlb` **and** `vw-mcp.vwr` into `%APPDATA%\Nemetschek\Vectorworks\2027\Plug-ins\`
   (paste that path into File Explorer's address bar).
3. Start Vectorworks. Open **Tools › Plug-ins › Plug-in Manager… › Third-party Plug-ins**, turn on
   **vw-mcp**, and restart Vectorworks.
4. **Help › vw-mcp Status…** should open the status palette. Open a new blank drawing.

Check that the plug-in started: `%APPDATA%\vw-mcp\instances\` should hold one `<number>.json` file while
Vectorworks runs.

## 4. Test

In a PowerShell window in the repository folder, once:

```powershell
cd relay; npm ci; cd ..
```

Then run each test and compare with the expected result. Each prints the job's JSON result.

| # | Command | Expect |
|---|---|---|
| 1 | `node tools/mcp-call.mjs vw_bridge_status '{}'` | `"connected": true`, `"documentOpen": true`, `plugin.version` 0.2.0, a `vwBuild` string |
| 2 | `node tools/mcp-call.mjs execute_script --file tools/smoke/01-create.py` | `"ok": true`; a rectangle appears; Edit › Undo removes it in one step (then Redo it) |
| 3 | `node tools/mcp-call.mjs execute_script --file tools/smoke/02-rollback.py` | `"ok": false`, `"rolledBack": true`; no new rectangle |
| 4 | `node tools/mcp-call.mjs execute_script --file tools/smoke/03-check.py` | stdout `{"keep": true, "rollback": false}` |
| 5 | `node tools/mcp-call.mjs execute_script --file tools/smoke/05-timeout.py --opts '{"timeoutSec":3}'` (in the older *Windows PowerShell 5.1*, write `'{\"timeoutSec\":3}'`) | stops after about 3 s with a timeout error and `"rolledBack": true`; Vectorworks stays responsive |
| 6 | Run `04-dialog.py` (below) | see below |
| 7 | Open a Vectorworks menu and keep it open, then run test 2 in PowerShell | the job waits; it runs only after the menu closes |
| 8 | Drag the Vectorworks window around (keep the mouse down) while running test 2 | the job runs only after you let go |
| 9 | In the status palette, use a **Copy** button (Connect AI tab) and paste into Notepad | the text pastes |
| 10 | Status palette, Activity | the jobs above are listed, the failed ones marked rolled back |

**Test 6, dialog wait.** Run `node tools/mcp-call.mjs execute_script --file tools/smoke/04-dialog.py`. An
Object Preferences dialog opens (it needs Spotlight's Stage Deck; edit the script for another plug-in object
otherwise). **Leave the dialog open**, and in a second PowerShell window run test 1 again. Expect
`waitingOn` with `"kind": "dialog"`, the dialog's title, and the job's number; the palette shows
"Job N is waiting for you". Close the dialog (Cancel); the first window then gets the job's result.

If **Vectorworks crashes or hangs** in any test, note which one, and see below.

### Connecting Claude (optional)

After the tests pass, Claude Desktop or Claude Code can use it. For Claude Code:

```powershell
claude mcp add vw-mcp -- node C:\dev\vw-mcp\relay\server.mjs
```

## What to send back

- **Build errors:** the *Output* window's full text (not just the Error List), or the `msbuild` output.
- **A test that fails:** its number and the full JSON it printed.
- **A crash:** what you were doing, and the crash dump if there is one. Vectorworks' own crash reporter may
  offer to send a report to Vectorworks; that one doesn't reach us. Windows keeps a dump only if
  *LocalDumps* is turned on: see Microsoft's "Collecting User-Mode Dumps".
  Send the matching `vw-mcp.pdb` with it.
- **Log lines:** the plug-in writes `[vw-mcp] …` lines with `OutputDebugString`. Microsoft's free
  **DebugView** (Sysinternals) shows them live; save its log when something goes wrong.

## Notes for whoever fixes compile errors

- `plugin\vw-mcp.vcxproj` imports the SDK's `NNA_PluginBuild_RELEASE.props`, which sets
  `/Zc:wchar_t-` (wchar_t not a built-in type) to match the SDK libraries. Keep it, or linking against
  `VWSDK.lib` fails.
- `src\Prefix.h` includes `winsock2.h` before `windows.h` (cpp-httplib needs it) and defines `NOMINMAX`.
- Windows-only code is under `#if GS_WIN` in `src\Platform.h`, `bridge\Bridge.cpp` (timer, dialog
  detection, discovery file, port binding), `bridge\ScriptRunner.cpp` (Vectorworks version) and
  `palette\StatusPalette.cpp` (clipboard, palette URL).
- **Dialog detection is a guess that needs checking**: a modal dialog is "up" when Vectorworks' main frame
  (the largest visible unowned window of the main thread) is disabled, and its title comes from
  `GetLastActivePopup`. Test 6 checks it.
- On macOS the job timer never fires inside a dialog's or menu's own event loop. On Windows `WM_TIMER`
  does, so the timer callback refuses to start a job while a dialog is up, a menu is open, the window is being
  moved or sized, or another job is running (tests 6–8).
- The safety table (which `vs.*` calls are refused) was built by crash-testing on macOS. Some calls,
  dialog ones especially, may behave differently on Windows. Passing the tests above doesn't cover that.
