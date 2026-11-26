# R2R AI Assistant VST3 (Starter V1)

A JUCE-based Windows VST3/Standalone chat assistant for DJ remix production.

## Features in this starter
- AI chat using OpenAI-compatible Chat Completions endpoint
- DJ R2R Music-focused system prompt (EDM, Circuit Remix, Psy Trance, mixing/mastering)
- Hindi/English responses
- API key field and model field in the plugin UI
- Audio pass-through (the V1 plugin does not alter audio)

## Build on Windows
1. Install Visual Studio 2022 with Desktop Development with C++ and CMake tools.
2. Install Git and CMake.
3. Open Developer PowerShell and run:
   ```powershell
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   ```
4. JUCE is fetched by CMake; first build needs internet.
5. VST3 output is usually under `build/R2RAIAssistant_artefacts/Release/VST3/`.

## API key / costs
You need your own OpenAI API key and API billing. ChatGPT subscriptions do not include API usage. Do not share your key with anyone. This starter keeps the key in the plugin's field only for the current session and does not persist it.

## Important V1 notes
This is a development starter, not a fully tested release. It is a chat assistant shell; it does not yet analyze audio, detect BPM/key, or generate MIDI. Test in a DAW and review API provider/model availability before use.


## GitHub Actions: build a Windows VST3 without a local Windows build
This starter includes `.github/workflows/windows-build.yml`. Upload/push the project to a GitHub repository, then:
1. Open the repository's **Actions** tab.
2. Choose **Build Windows VST3** and press **Run workflow** (or push to main/master).
3. When the workflow succeeds, open the run and download artifact **R2R-AI-Assistant-Windows-Release**.
4. Extract it; the VST3 plugin bundle should be included.

This CI workflow is provided but has not yet been run or verified in this project.
