# Changelog

All notable changes to this project will be documented in this file.

Format: [Semantic Versioning](https://semver.org/)

## [Unreleased]

## [0.2.0] - 2026-12-21
- P0 sound engine: live capture (4 s), Live/Freeze modes (Auto reserved), Position, Length (20-1000 ms), Pitch (+/-24 st), Mix, Output
- IR built on a background thread, energy-normalised with a +12 dB per-frequency cap
- Render test: tonal resonance safety and CPU checks
- CI report trimmed to keep token use low
- Rebuild started from spec (docs/SPEC.md); v0.1 source was lost
- Skeleton processor (pass-through + Output gain) with generic editor
- CI on macOS: build, headless render test, pluginval (strictness 10), auval; results published to the ci-logs branch
- CLAUDE.md with the build/verify/fix loop

## [0.1.0] - 2026-05-22
- Initial scaffold
