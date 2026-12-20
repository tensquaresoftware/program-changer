# AGENTS.md — Program-Changer

Réponds à Guillaume en français. Code, identifiants, chemins, commandes : anglais tels quels.

Plugin JUCE 8 (`juce_add_plugin`), formats AU + VST3 + Standalone. Ce n’est pas une app `juce_add_gui_app`.

Arbre source : `Source/PluginProcessor.h`, `Source/PluginProcessor.cpp`, `Source/PluginEditor.h`, `Source/PluginEditor.cpp`. Pas de `Source/Core/` ni de `Source/GUI/` dans l’arbre actuel.

`.luthier.json` est un sidecar Luthier, pas un overlay BMad. Pas de BMad dans ce dépôt.

## Règles

Produit, à conserver :

- `.cursorrules` (anglais, court)

Socle commun, `.cursor/rules/` :

- `communication-fr.mdc`
- `commits-on-request.mdc`
- `repo-language.mdc`
- `comments.mdc`
- `clean-code-principles.mdc`
- `solid.mdc`

Pack C++, `.cursor/rules/` :

- `cpp-standards.mdc`
- `clean-code.mdc`
- `tests.mdc`
- `juce-layers.mdc`
- `cmake-clone.mdc`
- `realtime.mdc`
- `merge-ready.mdc`
- `branch-pr-flow.mdc`

Ne pas coller l’overlay BMad. Le métier reste dans le dépôt.

## Fin de tâche de code

Build du preset local. Apple Silicon Debug :

```bash
cmake --preset macos-debug-arm64 && cmake --build --preset macos-debug-arm64
```

Autres machines : le preset de la plateforme dans `CMakeUserPresets.json` et `README.md`.

Ce lot règles n’ajoute **pas** de porte. Pas de `Scripts/quality/run_quality_gate.sh`. Pas de CI GitHub. Pas de binaire de tests Core. Ne pas inventer ces fichiers.

## Construction — état réel

- Presets dans `CMakeUserPresets.json` versionné ; pas de `CMakePresets.json` public
- Chemins machine déjà dans `CMakeLists.txt`, `CMakeUserPresets.json`, `.luthier.json`
- Copies système / artefacts : ON
- JUCE 8 via `JUCE_DIR` ou chemins SDK du mainteneur

La cible pack (`cmake-clone.mdc`) n’est **pas** encore l’état du dépôt. Ne pas remodeler CMake, presets, README ni `.luthier.json` dans le lot règles.

## Git

Commit, push, PR, merge : seulement sur demande explicite.
