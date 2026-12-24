# GoNorth Importer for Unreal Engine

Imports JSON exports produced by [GoNorth](https://github.com/steffendx/GoNorth)
(`JsonExporter`) into `UGoNorthObjectDataAsset` DataAssets.

## What it imports

- NPC / item / skill exports: `Id`, `Name`, flex `Fields`, `Tags`, `IsPlayerNpc`
- NPC `Dialog`: PlayerText / NpcText / Choice / Action / Condition / Reference nodes and `Link`s
- NPC `StateMachine`: `State`s and transitions

## Use

1. Enable the plugin in the `.uproject` (Editor).
2. Export an object from GoNorth (JSON format).
3. From Python (editor console / MCP):

```python
unreal.GoNorthImporter.import_go_north_file(r"C:\Exports\LyraTheGuide.json", "/Game/GoNorth")
```

or from Blueprint: `UGoNorthImporter::ImportGoNorthFile` / `ImportGoNorthDirectory`.

Sample export: `Tests/LyraTheGuide.json`.

## v0.1 limitations

- No runtime dialog player yet (DataAssets only).
- Aika chapter/quest graphs and Karta map markers are not imported yet.
