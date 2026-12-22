# RailPilotAI

RailPilotAI runs a rideable six-car train on a permanent loop around Chernarus in DayZ. It stops at each station for five minutes, operates the level crossings, brakes for large obstacles and resumes from its last valid save after a server restart or crash.

Players receive in-game announcements in English when the train arrives, departs or skips a blocked station. Arrival announcements give the stop duration and the next station.

After an obstacle bypass, the train waits at its new position for two minutes so passengers can catch up and board again.

**Route**  
Komarovo → Kamenka → Zelenogorsk → Myshkino West Yard → Novaya Petrovka → Severograd → Novodmitrovsk → Svetloyarsk → Berezino North → Solnechny → Kamyshovo → Elektrozavodsk → Chernogorsk → Balota → Komarovo

- [See RailPilotAI in game](https://youtu.be/flaP-WDbHXk)
- [Server setup and configuration](server/README.md)
- [Source layout and build inputs](docs/SOURCES.md)
- [Credits and licences](docs/CREDITS.md)

The standard mod includes narrow construction protection along the train's path, including support for BaseBuildingPlus. The optional Moving AI Convoy adapter lets supported road convoys wait at closed crossings and continue after the barriers open. [See the crossing demo.](https://www.youtube.com/shorts/LWDcQ2tpJhc)

## Workshop downloads

| Mod | When to install it |
| --- | --- |
| [RailPilotAI](https://steamcommunity.com/sharedfiles/filedetails/?id=3843571678) | Required on the server and clients. The train runs on standard Chernarus and automatically detects [Chernarus Winter Overhaul](https://steamcommunity.com/sharedfiles/filedetails/?id=3855130759). |
| [Moving AI Convoy Compatibility](https://steamcommunity.com/sharedfiles/filedetails/?id=3843573149) | Optional. Load after RailPilotAI and [Moving AI Convoy](https://steamcommunity.com/sharedfiles/filedetails/?id=3767913539). |
| [Christmas Event](https://steamcommunity.com/sharedfiles/filedetails/?id=3856818391) | Optional. Load after RailPilotAI. See the [seasonal setup guide](docs/CHRISTMAS.md) for installation, the event switch and removal. |

On climbs the train slows to 30 km/h on moderate grades and 25 km/h on steep grades. The lead locomotive emits exhaust and occasionally sounds its horn between stations. The horn uses a distance curve with a maximum range of 3 km.

The [change log](CHANGELOG.md) covers the 22 December 2026 Winter release. See [source layout](docs/SOURCES.md) for build inputs and [audio provenance](docs/AUDIO_CC0.md) for the current diesel and horn samples.

## Licence

The original RailPilotAI code is available under the [GNU General Public License v3.0](LICENSE). You can fork and modify it. When distributing a modified version, keep the covered code under GPLv3 and provide its corresponding source. See the [credits and asset terms](docs/CREDITS.md) for the recordings and Bohemia Interactive assets.
