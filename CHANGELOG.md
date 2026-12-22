# RailPilotAI change log

## 2026-12-22 ? Winter update

- The train detects [Chernarus Winter Overhaul](https://steamcommunity.com/sharedfiles/filedetails/?id=3855130759) and uses the winter railway and level crossings automatically. Standard Chernarus remains supported.
- Restored the horn's distance attenuation and 3 km maximum range. Updated the audio checks for the engine, horn and distance curve. The diesel and horn use the [CC0 recordings](docs/AUDIO_CC0.md).
- [Workshop notes](https://steamcommunity.com/sharedfiles/filedetails/changelog/3843571678/) and [source checksums](docs/SOURCES.md#matching-the-december-release) identify the distributed build.

## 2026-12-20 ? Moving AI Convoy Compatibility

Corrected the Workshop ID in the adapter's `meta.cpp` for launcher and server detection. The adapter PBO is unchanged. Server administrators should update the [Workshop item](https://steamcommunity.com/sharedfiles/filedetails/?id=3843573149).

## 2026-12-15 ? Christmas Event

The [optional seasonal add-on](docs/CHRISTMAS.md) decorates the train with lights, snowmen and gift boxes. Administrators can disable it in `RailPilotChristmas/Settings.json` or remove it from both mod lists between seasons.

## 2026-12-06 ? Climbing speeds

The train slows to 30 km/h on moderate climbs and 25 km/h on steep climbs. The route includes speed profiles and recovery data for these sections.

## 2026-11-30 ? DayZ compatibility

Fixed compilation of the construction scripts on DayZ 1.30.164423.

## 2026-11-28 to 2026-11-29 ? Locomotive effects

Added occasional horn signals during travel and visible locomotive exhaust.
