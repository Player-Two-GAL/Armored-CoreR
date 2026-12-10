# Colony original environment kit

Three original layouts, not replicas of disc stages. No disc content is included.
Generate with `python3 tools/maps/colony_environment_kit.py ./out`. Each zip
contains a standard OBJ and MTL, importable into Blender after extracting. The
JSON manifests enumerate semantic module families, bounds and source triangles.
Use the existing upstream converter with `--up z --id 200 --import-dir <test-import>`;
use a disposable import directory first. IDs 200–202 are CI-only; choose a free
stage ID supported by the game for local play. The preview is a converter image,
not an engine screenshot. All decorative geometry is solid in this importer.

- Ember Foundry: process vessels, offset blast baffles, service blocks, gantries.
- Crosswind Switchyard: twin elevated freight decks, four ramps, ground routes.
- Obsidian Relay: four tower landmarks, central elevated deck with open underside,
  north/south ramps, utility banks.

Each map has two grounded markers. Ramps have slopes below 45 degrees. Meshes
are rigid, not animated; the set pieces do not yet have mission or damage logic.
The test verifies deterministic archive generation, converter acceptance,
texture/UV parsing, floor probes at starts and facing through upstream C code.
This does not establish route clearance, actual movement/boost behavior,
draw performance or art acceptance. No claim of native gameplay screenshots.

Transfer to original RAVEN: use the independent generator's semantic asset
families and source OBJ as inputs to original Blender/Godot work; never copy
disc meshes or upstream unlicensed implementation into the original game.
