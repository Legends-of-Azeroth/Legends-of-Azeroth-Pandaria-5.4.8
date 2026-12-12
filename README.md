**Mists of Pandaria 5.4.8 Build 18414**

Discord link: https://discord.gg/byBCHbwJEg

Client exe files" https://mega.nz/file/xUJDkIDA#I3TMdPymMw8ISNwIUgSaXLl5oHJHYFxAKyPNMXUQjgY

## Requirements
+ Platform: Linux, Windows or Mac
+ AMD64 or AArch64 CPU architecture
+ MySQL = 5.7 / 8.0-8.1
+ CMake ≥ 3.27.2 
+ OpenSSL = 1.1.1 / 3.0-3.1.1 (3.2.0 not supported) (MySQL >= 8.0.33)
+ Boost ≥ 1.85.0_msvc 14.3 x64 / 1.81 above Linux
+ Windows SDK version 10.0.22621
+ MS Visual Studio (Community) ≥ 16.4 (2019) (Desktop) (Not previews) 
+ GCC >= 13.0, Clang >= 12.0 

## Player bots
Playerbots is in a early stage of developpement, you may encounter bug crash and other unexpected issues.
Its HIGHLY recommanded to disable ELUNA with bot enable.

Few thing to get it working beside importing databases:
+ copy playerbots.conf into your build dir directory or where your executables are
+ you MUST have enUS dbc in order to make bots functionnal
+ add to your worldconf the following settings
	-> PlayerbotsDatabaseInfo = "127.0.0.1;3306;root;root;mop_playerbots"
	-> PlayerbotsDatabase.WorkerThreads     = 1
	-> PlayerbotsDatabase.SynchThreads     = 1
	-> Logger.playerbots=3,Console Server
+ the first start may take times, be patient let everything load and randomize


## Vale of Eternal Blossoms (original phase)
Restore the Vale of Eternal Blossoms to its pre-5.4 (restored) look, or switch
back to the default 5.4 (destroyed) look. Talk to Chromie near the Seat of
Knowledge to toggle. The choice is saved per character and is not reset when
you leave the zone.

The restored state (phase `3402`) swaps the Vale terrain back to the base 5.0
map (client map `2000`) and hides the 5.4 destruction content (the sha-outbreak
area phase and the Horde-destroyed spawns); the destroyed state (phase `3403`)
is the stock 5.4 Vale. The restored Golden Pagoda quest hub and the phase-aware
Vale music are brought back as well. The state is stored as a hidden rewarded
quest (`900001`) so it persists across logins.

### Build
+ CMake option `VALE_PHASE` (default OFF). Build with `-DVALE_PHASE=1` to
  include the feature; the script and the related core code are excluded from
  compilation when it is off.
+ Apply `sql/updates/master/custom/vale_phase.sql` to the world database.

### Client patch (required)
The restored terrain is a client-side terrain swap (map `2000`, phase `3402`).
Generate the client MPQs and the patched `Map.dbc`/`Phase.dbc` from your own
5.4.8 client with `contrib/vale-patch-builder` (full docs in its README).

Build the tool:

```sh
python3 contrib/vale-patch-builder/build.py linux
```

Run it against your client (Windows prebuilt exe or the built binary):

```text
ValePatchBuilder.exe --client "C:\Games\World of Warcraft" --server-dbc "C:\Server\data\dbc"
```

It writes two `wow-update-*.MPQ` archives into `Data` and patches the server
`Map.dbc`/`Phase.dbc`. Without this client patch the restored Vale shows
missing/broken terrain.

Thanks [Webduelist](https://github.com/Webduelist) for the Vale of Eternal Blossoms original-phase feature.

## Copyright
License: GPL 2.0

Read file [COPYING](COPYING.md)

## Authors &amp; Contributors
Read file [THANKS](THANKS.md)

## Build Status
[![windows-build](https://github.com/Legends-of-Azeroth/Legends-of-Azeroth-Pandaria-5.4.8/actions/workflows/windows-build-release.yml/badge.svg?branch=master)](https://github.com/Legends-of-Azeroth/Legends-of-Azeroth-Pandaria-5.4.8/actions/workflows/windows-build-release.yml)
[![linux-gcc-build](https://github.com/Legends-of-Azeroth/Legends-of-Azeroth-Pandaria-5.4.8/actions/workflows/linux_gcc.yml/badge.svg?branch=master)](https://github.com/Legends-of-Azeroth/Legends-of-Azeroth-Pandaria-5.4.8/actions/workflows/linux_gcc.yml)

<a href="https://scan.coverity.com/projects/legends-of-azeroth-mop">
  <img alt="Coverity Scan Build Status"
       src="https://scan.coverity.com/projects/26941/badge.svg"/>
</a>
<a href="https://scan.coverity.com/projects/legends-of-azeroth-mop">
  <img alt="Coverity Scan Build Status"
       src="https://img.shields.io/coverity/scan/26941.svg"/>
</a>
