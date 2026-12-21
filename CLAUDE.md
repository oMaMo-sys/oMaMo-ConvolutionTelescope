# Convolution Telescope FIR — instructions for Claude

T (the owner) is a music producer, not a coder. Claude writes all the code. T should never have to
load a broken build in Ableton, read an error and pass it back. The pipeline below catches errors and
Claude fixes them before T sees anything.

## What this is
Live convolution effect (VST3 + AU, JUCE, macOS). Grabs a slice of incoming audio, turns it into an
impulse response and convolves the input with it, with a tempo-synced musical randomizer deciding
when and where to grab. Full spec: `docs/SPEC.md`. Spec master copy: Notion page
"Convolution Telescope FIR" (https://app.notion.com/p/364678aa7ab781fa98b8c9793d1f2e9f).
Use whichever was edited last; keep both in step when the spec changes.

## Current stage
P0 sound engine (v0.2.0) waiting for T to listen. Built: P0 sound engine
(Live/Freeze, Position, Length, Pitch, Mix, Output). The sequencer comes only after T approves the
P0 sound in Ableton.

## Rules
1. `main` only ever holds code that passed CI. Work on a branch; merge to `main` only when CI is green.
2. `VERSION` is the only version source. Bump it (semver) when a feature is finished, and add a
   `CHANGELOG.md` entry.
3. Commit messages: `oMaMo-ConvolutionTelescope v<VERSION>: <description in T's own words>`.
4. Never stall because T's Mac is offline. GitHub is the source of truth; GitHub's Mac runner is
   the build machine; T's Mac is only for the final listen.
5. Audio thread: no allocation, no locks, no file or console I/O, no waiting on other threads.
   Prepare everything in `prepareToPlay`. Build impulse responses on a background thread.
6. Never change `PLUGIN_MANUFACTURER_CODE` (OmMo), `PLUGIN_CODE` (CnTl) or `BUNDLE_ID`.
   Changing them makes Ableton treat it as a different plugin and breaks T's saved projects.
7. Never rename or delete a parameter ID once released. Add new ones instead, so old Ableton
   projects still load.

## The build → verify → fix loop (do this for every change)
1. Make the change on a branch (e.g. `feat/p0-engine`, `fix/<what>`), commit, push.
2. CI (`.github/workflows/ci.yml`) runs on a macOS runner: build → render test → pluginval
   (strictness 10) → auval. It writes the result to the `ci-logs` branch as
   `<branch with / replaced by _>/latest.md`.
3. Wait for the report for *your* commit: `scripts/ci-wait.sh` (blocks up to 9 min, fits one
   tool call; run it again if it prints `WAITING`). A run usually takes 6–15 min, longer when
   GitHub's Mac runners are busy. If it prints `INFRA:` the job never ran (GitHub capacity, runner
   retired, cancelled): that is not a code bug and doesn't count as a fix attempt. Re-trigger with
   an empty commit (`git commit --allow-empty -m "ci: retry"`) and wait again.
4. If `result: failure`: read the report (compiler errors are listed first, then the tail of each
   log, then crash reports), fix the cause, push again. Don't weaken or skip a test to get green
   unless the test itself is wrong, and then say so.
5. Stop after 5 failed attempts on the same problem. Tell T in plain words what is broken and what
   was tried. Don't keep burning time.
6. If `result: success`: merge the branch into `main` (fast-forward), push, and tell T the build is
   ready to listen to. If VERSION changed, the `main` run builds the universal DMG and publishes
   GitHub Release `v<VERSION>` by itself (don't push tags; this session can't).

## Keep token use low in the loop
- Wait with `scripts/ci-wait.sh` only. Never poll the GitHub API or UI by hand, and print nothing while waiting.
- Read only the report (it is already trimmed: a one-line result, then only the failing step's errors). Don't open full CI logs or the GitHub UI unless the report is not enough.
- Fix with small targeted edits. Don't re-read files you just wrote; don't reprint code.
- Batch related fixes into one push. Don't push to test a guess you can check locally (syntax, scripts).
- Status updates to T: one or two sentences.

## What each check catches
- **Build**: compile and link errors.
- **Render test** (`tests/RenderTest.cpp`): NaN/inf output, runaway level, silence-in not decaying
  to silence, broken state recall, crashes at 44.1/48/96 kHz and block sizes 1–2048, with
  parameters fuzzed. Add a check here whenever a new feature could fail in a new way
  (e.g. IR swap clicks, CPU per block for the convolution engine).
- **pluginval**: loads the VST3 like a host, opens the editor, runs automation, threading and
  state tests. This is what catches "won't load in Ableton".
- **auval**: Apple's Audio Unit validator.

What still needs T: how it sounds and feels, and the rare Ableton-only quirk. When T reports one,
turn it into a test first, then fix it.

## Getting builds to T
- Every green push: Actions → run → "Artifacts" (needs GitHub login).
- Each new VERSION on `main`: GitHub Releases has the DMG. `docs/INSTALL.txt` explains install and the
  quarantine step (builds are unsigned).

## After a session
Update the Notion page: Current Version, Next Action, Version Log, Known Bugs.
