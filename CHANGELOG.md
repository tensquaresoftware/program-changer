# Changelog

All notable changes to this project will be documented in this file.

The format is based on Keep a Changelog.

## Unreleased

- Gate tagged releases on green `ci-success`, then rebuild Release on macOS, Windows, and Linux. ZIP packaging stays later product work.
- Require each chantier to land on a dedicated branch; keep `main` for green PR merges.
- Keep Program Change send safe between the audio thread and the editor.
- Send Program Change from Standalone to the selected MIDI output port.
- Let the user pick a MIDI output port and restore that port from host state.
- Let the user pick MIDI channel 1 to 16 and restore that channel from host state.
- Restore the current program from host state and expose 128 host programs named `Program 1` to `Program 128`.
- Build against JUCE 9.0.7. Product version stays `1.0.0`.
- Add an explicit MIT `LICENSE` file. No version bump.
