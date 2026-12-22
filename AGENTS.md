# AGENTS.md — Program-Changer

Réponds à Guillaume en français. Code, identifiants, chemins, commandes : anglais tels quels.

Plugin JUCE 9.0.7 (`juce_add_plugin`), formats AU + VST3 + Standalone. Ce n’est pas une app `juce_add_gui_app`.

Arbre source plat : `Source/PluginProcessor.*`, `Source/PluginEditor.*`, `Source/ProgramNumber.*`, `Source/MidiChannel.*`, `Source/ProgramChangeRequest.h`, `Source/ProgramControl.h`, `Source/MidiChannelControl.h`, `Source/MidiOutputControl.h`, `Source/HostPrograms.*`. Pas de `Source/Core/` ni de `Source/GUI/`.

`.luthier.json` est un sidecar Luthier, pas un overlay BMad. Pas de BMad dans ce dépôt.

## Règles

Produit, à conserver :

- `.cursorrules` (anglais, court)

Socle commun, `.cursor/rules/` :

- `communication-fr.mdc`
- `commits-on-request.mdc`
- `chantier-on-branch.mdc`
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
- `quality-contracts.mdc`
- `quality-review.mdc`

Ne pas coller l’overlay BMad. Le métier reste dans le dépôt.

## Portes (fin de tâche de code)

Depuis la racine :

```bash
bash Scripts/quality/run_quality_gate.sh
```

Mêmes commandes qu’en CI. Seuils sur le **diff**, pas Boy Scout du fichier entier.

Portes actuelles, bloquantes : chemins machine, commentaires, plafonds, couches, temps réel.

Portes d’essai, tout l’arbre `Source/` et `Tests/` : nommage, magie numérique, format, anglais, contrats testables. Auto-test : `Scripts/quality/test_trial_gates.py`. Mode : `quality-gate.json` → `trial_gates_mode` (`block`). Elles font échouer la commande.

`clang-format` : `.clang-format` d’essai. S’il est absent du `PATH`, la porte format garde les contrôles texte (tabulations, espaces de fin, `NULL`) et cherche aussi `xcrun`. Dette datée seulement si aucun `clang-format` n’est trouvable.

Si une porte échoue : corriger le finding. Ne pas assouplir les plafonds.

Fin de tâche : portes, puis revue courte `quality-review.mdc` (SOLID, DRY, KISS, temps réel).

Build du preset local. Apple Silicon Debug :

```bash
cmake --preset macos-debug-arm64 && cmake --build --preset macos-debug-arm64
ctest --test-dir Builds/macOS/ARM/Debug --output-on-failure
```

## Construction

- Presets publics : `CMakePresets.json`
- `CMakeUserPresets.json` hors Git
- Copies plugin / artefacts : opt-in, OFF par défaut
- Pas de chemin machine commité
- JUCE 9.0.7 : `JUCE_DIR` (env ou preset local), pin CI `9.0.7`
- Tests Core : `Program-ChangerTests` via CTest

## Changelog

Un changement produit visible se date dans CHANGELOG.md sous Unreleased.

## Licence

La licence du dépôt est MIT. Le fichier est `LICENSE`.

## Git

Un chantier se fait sur une branche (`chantier-on-branch.mdc`). Commit, push, PR, merge : seulement sur demande explicite.
