# Plugin Spec — Convolution Telescope FIR (v0.2 rebuild)

Master copy: Notion page "Convolution Telescope FIR". Keep this file and Notion in step.

## Concept
Live convolution effect. It grabs a slice of the incoming audio, turns it into an impulse response (IR), and convolves the incoming audio with it. Slices are grabbed by a tempo-synced, musical randomizer.

## Why a rebuild
The v0.1 source code was never pushed and isn't on T's Mac in `~/oMaMo-plugins`. v0.1 compiled and made a DMG but would not load in Ableton. If the v0.1 source turns up, keep it on a `v0.1-salvage` branch for reference.

## Scope v1
- Stereo in, stereo out. No sidechain in v1. Sidechain is planned for v2: capture the slice from another track.
- Formats: VST3 + AU, universal binary (Apple Silicon + Intel) for releases.
- Host: Ableton Live 12 first.
- UI: plain generic knobs to test the sound. Figma layout comes after the sound is approved.

## Prototype stages
- **Skeleton** (now): pass-through + Output gain, proves build/test/validation pipeline.
- **P0**: Live / Freeze, Position, Length, Pitch, Mix, Output. Separate IR per channel. Pass = loads, no clicks, CPU acceptable, sounds interesting on drums. If it doesn't, stop before the sequencer.
- **P1**: Capture A/B, Morph, Envelope, Auto mode.
- **P2**: grab sequencer + randomizer.

## Signal flow
Input -> capture buffer (ring, 4 s) -> IR builder (window, pitch, morph, normalise) -> convolution -> envelope follower -> dry/wet -> output

## Parameters
- Mode: Live / Freeze / Auto
  - Live: refresh the IR from the input buffer at a fixed rate (start at 4 times per second)
  - Freeze: hold the current IR
  - Auto: capture a new IR when the input crosses a transient threshold
- Capture A / Capture B: store the current window into slot A or B
- Position: 0-1, where in the buffer the window starts
- Length: 20-1000 ms (1 s confirmed enough by T; capped for CPU)
- Pitch: -24 to +24 semitones, by resampling the IR (this also changes its length)
- Morph: 0-1, blend between slot A and B
- Envelope: 0-1, how much of the input's dynamics are imposed on the output
- Mix: 0-100 %
- Output: -24 to +12 dB

## Grab sequencer + randomizer (P2)
Goal: grabs that are random but musical, not perfectly on the grid and not pure noise.

- Timing: synced to host tempo. Grid: 1/4, 1/2, 1 bar, 2 bars
- Drift: 0-100 %. Each grab lands randomly early or late around the grid
- Chance: 0-100 %. Some steps skip the grab, so the old slice keeps playing
- Algorithm switch, 4 modes:
  1. Turing loop (generator + lock)
     - Steps: 2-32
     - Generate: rolls a new random sequence
     - Lock: holds that sequence on a loop
     - Revolve: how fast a locked loop drifts (0 = fixed, slow = one step every few bars, fast = reshapes every pass)
     - Recall slots: 8. Save the current loop and jump back to it. Recalls switch on the next bar. Saved with the Ableton project
     - Chain: tick any 2-8 saved slots and the sequence moves between them every 1, 2 or 4 passes
     - Shuffle: 0 = play ticked slots in order; higher = jumps to a random ticked slot more often (separate from Chance)
     - Called "Chain", not A/B, to avoid confusion with the IR Morph A/B slots
  2. Euclidean: hits spread evenly across the bar. Hits and Rotate knobs
  3. Markov: each step depends on the one before. Cut it if it does not sound different enough from Turing
  4. Chaos: fully random
- Targets: grab timing, Position and Pitch
- Pitch snaps to a scale (chromatic, major, minor, pentatonic)
- Amount: tight to loose, for whichever algorithm is selected
- Seed: same settings give the same pattern on playback

## Technical Notes
- JUCE dsp::Convolution with a non-uniform partition head for low latency. Report latency to the host.
- The IR is built on a background thread, never on the audio thread. The audio thread only writes into a preallocated ring buffer.
- Morph blends the two IRs into one before loading (one convolver, not two). Use Convolution's built-in crossfade when swapping IRs.
- Every new IR is normalised by energy.
- All parameters smoothed. No allocation and no locks on the audio thread.
- UNTESTED: refreshing a 1 s IR 4 times per second may be too expensive. Measure this first (add a CPU check to the render test).

## Done when (v1)
- CI green: build, render test, pluginval strictness 10, auval
- Loads, plays and recalls its state in Ableton 12 on T's Mac
- No clicks when switching modes or moving Position, Length and Morph
- CPU per instance measured at 48 kHz / 128 samples and written down here

## Build pipeline
See `CLAUDE.md` and `.github/workflows/ci.yml`. Every push builds and verifies on GitHub's macOS runner. Tags `v*` also build a universal DMG and publish a GitHub Release. Builds are unsigned; `docs/INSTALL.txt` covers install.

## Version Log
| Version | Date | What changed |
|---------|------|--------------|
| v0.1 | 2026-05 | Initial build. Compiled, DMG created, would not load in Ableton. Source lost |
| v0.1.x | 2026-12 | Skeleton + CI pipeline |

## Known issues from v0.1 (for reference, the code is gone)
- IrWorker was never initialised in prepareToPlay() (likely cause of the load failure)
- Editor size not set, components never added
- Sidechain bus suspected of confusing the VST3 wrapper (unconfirmed)
