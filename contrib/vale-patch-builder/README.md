# ValePatchBuilder

Builds the original (pre-5.4) Vale of Eternal Blossoms as a client terrain
phase for World of Warcraft 5.4.8 (build 18414).

The tool does **not** contain any Blizzard files. It reads the base 5.0 map
tiles out of the user's own 5.4.8 client - they are still inside
`Data/expansion4.MPQ`; later patches only overlay the destroyed version - and
writes two update archives plus patched `Map.dbc` / `Phase.dbc` files for the
server.

The server-side database changes are in
`sql/updates/world/2026_12_11_01_world.sql`. The runtime phase toggle needs the
core changes in the same pull request (`Player::ApplyValePhase`, the Chromie
gossip script and its registration).

## Requirements

* A stock World of Warcraft 5.4.8 (18414) client, any locale.
  A 5.0 client is not required and files are never copied between clients.
* Windows 7 or newer for the prebuilt executable, or a C++17 compiler for
  building it yourself.
* About 250 MB of free disk space while it runs.
* No administrator rights.

## Building

From the repository root:

```sh
python3 contrib/vale-patch-builder/build.py linux
python3 contrib/vale-patch-builder/build.py windows      # MinGW-w64
python3 contrib/vale-patch-builder/build.py windows32
```

The Linux build needs zlib and bzip2 development headers. If they are not in
the default location, set `VALE_DEVROOT` to a prefix containing
`usr/include` and `usr/lib/x86_64-linux-gnu`. The Windows cross-build reads the
MinGW binaries from `VALE_MINGW_BIN` (default `/usr/bin`) and uses the
`x86_64-w64-mingw32` / `i686-w64-mingw32` prefixes.

The build script reads StormLib's source list from
`dep/StormLib/CMakeLists.txt`; no separate StormLib checkout is needed.

## Usage

Windows:

1. Close World of Warcraft completely.
2. Run `ValePatchBuilder.exe`.
3. Select the World of Warcraft folder (the folder that contains `Data`).
4. Wait for `Done`, then start the game.

The World of Warcraft folder can also be dragged onto the executable.

Command line:

```text
ValePatchBuilder.exe "C:\Games\World of Warcraft"
ValePatchBuilder.exe --client "C:\Games\World of Warcraft" --locale enUS
ValePatchBuilder.exe --client "C:\Games\World of Warcraft" --server-dbc "C:\Server\data\dbc"
ValePatchBuilder.exe --help
```

Options:

| Option | Meaning |
| --- | --- |
| `--client PATH` | World of Warcraft folder, or its `Data` folder |
| `--locale NAME` | Locale folder, e.g. `enUS` (auto-detected) |
| `--build N` | Update archive build number (default: highest stock + 1) |
| `--out DIR` | Write the MPQs to `DIR` instead of the client |
| `--map-id N` | Client map id to create (default `2000`) |
| `--phase-id N` | Client/server phase id to use (default `3402`) |
| `--server-dbc DIR` | Patch `Map.dbc` / `Phase.dbc` in a server `data/dbc` folder |
| `--dry-run` | Read and validate, but write nothing |
| `--pause` | Wait for Enter before closing |
| `--help` | Show help |

If more than one World of Warcraft installation is found, pass `--client`.

## What it writes

Client:

```text
Data/wow-update-base-<build>.MPQ
Data/<locale>/wow-update-<locale>-<build>.MPQ
```

`<build>` is one higher than the newest stock `wow-update` archive, so the new
files win the client's patch stack. Re-running the tool replaces its own
previous patch.

Server (unless `--server-dbc` is used):

```text
server-dbc/Map.dbc
server-dbc/Phase.dbc
```

With `--server-dbc`, those files are patched in place and a timestamped `.bak`
copy is made first.

## Server setup

1. Copy `server-dbc/Map.dbc` and `server-dbc/Phase.dbc` into the server's
   `data/dbc` folder, or re-run the tool with
   `--server-dbc <server>/data/dbc`.
2. Apply `sql/updates/world/2026_12_11_01_world.sql` to the world database.
3. Rebuild/restart `worldserver`.

The SQL adds the hidden marker quest, Chromie's toggle gossip, the phase
separation for 5.4-only Vale spawns and the restored Golden Pagoda quest hub.
The phase is applied directly to the character by the server core, not through
`phase_area`, so leaving the Vale does not reset it.

## Removing the patch

1. Close the game.
2. Delete the two generated `wow-update-*.MPQ` files from `Data`.
3. Run the rollback statements at the bottom of the SQL update.
4. Restart `worldserver`.

The client DBC patch and map files can stay; with the marker quest and gossip
options gone, nothing can request the original Vale map anymore.

## Notes and limitations

* Only the terrain the player sees is swapped. Collision and the world map
  (`M`) stay 5.4; the minimap uses the original 5.0 artwork for the Vale
  because the swap map ships its own base tiles.
* The terrain swap is a real client phase (phase `3402` / map `2000`), applied
  per player. The server applies it from the hidden marker quest at login and
  when Chromie is used; it can also be changed by a spell, quest or GM command
  without another client patch.
* NPC placement is approximate. There is no complete pre-5.4 spawn database, so
  surviving NPCs stay in the common phase and only clear 5.4 destruction
  content is separated. The Golden Pagoda Golden Lotus hub was recreated at
  its original quest-giver position; other 5.0-only camps may still be sparse.
* Other zones are untouched. The swap map only contains Vale tiles; for every
  other tile the client falls back to the normal 5.4 terrain.
* Textures, models and minimap tiles all come from the user's own installation
  (base 5.0 map files under `World/Maps/HawaiiMainLand`).
* If other custom patches are installed, make sure they do not use map id
  `2000` or phase id `3402`. Use `--map-id` / `--phase-id` to pick different
  ids, and adjust the SQL accordingly.
* The executable is unsigned. Some antivirus products may warn about a small
  unsigned program that writes MPQ files. The source is in this directory.

## Credits

MPQ reading/writing uses [StormLib](https://github.com/ladislav-zezula/StormLib)
(Ladislav Zezula and contributors), statically linked. See `LICENSES.txt` for
the notices of StormLib, zlib, bzip2, LibTomCrypt and LibTomMath.
