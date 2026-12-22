# Source layout

- `src/addons/` contains the game scripts, add-on configurations and assets. The continuous route and service are in `first-route`. The construction corridor and large-obstacle handling have their own add-ons.
- `src/optional/ai-convoy-traffic/` contains the independent adapter for Moving AI Convoy. It requires RailPilotAI and Triumph's mod.
- [Christmas Event](CHRISTMAS.md) has its own source directory under `src/optional/christmas/`. Build and sign it separately.
- `recordings/` preserves historical recordings. For this release use the packaged OGG files alongside their add-on configurations. The [CC0 audio notes](AUDIO_CC0.md) identify both sources and processing steps.
- `server/` contains the service configuration example and the Svetloyarsk loot filter.
- `src/manifest.json` records the add-on prefixes, hashes of the distributed PBOs and SHA-256 checksums of the uncompressed geometry datasets.

## Matching the December release

The 22 December 2026 [Workshop build](https://steamcommunity.com/sharedfiles/filedetails/?id=3843571678) has manifest `6109288916600517958`. Its bundled `RailPilotAI-source.zip` has SHA-256 `93a5a4a03bc5528bf364cd2d25aae3ab305bad3545ca27a01eaacd236e4053e3`. The [manifest](../src/manifest.json) records the hashes of 18 core PBOs and the separate Moving AI Convoy adapter. Compare downloaded files with these hashes. Repacking or signing may produce different bytes.

The archive contains both `route.json` and `route.json.gz`. The repository keeps the compressed copy. The procedure below restores the same route data. The seasonal add-on has its own [source and PBO checksums](CHRISTMAS.md#build-and-verification).

## Working with route data

The larger generated JSON files are stored as gzip archives. From the repository root, run the following in Python 3 to restore them next to their archives. The script preserves existing files so local edits remain intact.

```python
import gzip
from pathlib import Path
import shutil

for archive in Path("src/addons").rglob("*.json.gz"):
    target = archive.with_suffix("")
    if target.exists():
        continue
    with gzip.open(archive, "rb") as source, target.open("xb") as output:
        shutil.copyfileobj(source, output)
```

When preparing an add-on, use the uncompressed file with its original name. Keep the prefix listed in the manifest. DayZ Tools and the relevant game dependencies are needed to build and run the mod. The distributed build came from the project's local packaging tools. A clean-checkout build has yet to be verified.

## Adapting another map

This revision ships as a single mod for Chernarus. A map port needs its own track geometry, stations, crossings and construction corridor. Several scripts also hardcode Chernarus and its route structure. A map-independent Core and a public map extension interface are potential community contributions.
