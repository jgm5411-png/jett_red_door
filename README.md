# Project Blu Unreal

Unreal Engine 5.9 hoverboard mechanics prototype for *Project Blu* (Chapter 3: *Test Run*). The Unity project and story manuscript remain in their sibling folders.

## Open

Open `ProjectBlu.uproject` with UE 5.9, or run `OpenProjectBlu.ps1` on this workstation (starts Unreal MCP on local port `8001`). Press **Play** in `/Game/Maps/L_BoardLab`.

## Controls

| Action | Keyboard | Xbox Controller |
|---|---|---|
| Throttle (push) | `W` | `RT` (analog) |
| Brake | `S` | `LT` (analog) |
| Steer | `A` / `D` | Left stick |
| Boost | `F` | `X` |
| Shift Up | `E` | `RB` |
| Shift Down | `Q` | `LB` |
| Drift / Carve | `Space` or `Left Shift` | `B` |
| Reset to launch | `R` | `A` |

## Core Mechanics

See [Docs/BoardMechanics.md](Docs/BoardMechanics.md) for the full mechanics and tuning reference.

- **Push & Pull Stick Shift (Gears 1–4):** Holding full throttle pushes **Pulse** past the green sweet spot (`60–85%`) into redline, building **Energy Overload** until an overload wipeout occurs at `100%`. Ease off throttle ("pull") to cool down, or shift up in the green zone for a **Perfect Sync** surge.
- **High-Speed Balance & Drifting:** Hard un-drifted turns above ~41 km/h rapidly drain **Balance** and trigger a turn wipeout at `0%`. Hold **Drift** (`B` / `Space` / `Left Shift`) to carve with slip angle, tighter turning, protected balance (ease off throttle mid-drift to recover balance), and a **Carve Boost** on clean release.
- **Boost (`X` / `F`):** Adds `+420 cm/s` above the current gear ceiling with faster acceleration at the cost of rapid Pulse/Overload buildup; locks out when Overload ≥ `75%` or Balance ≤ `25%`.
- **Procedural Rider Stance:** Manny (`UPoseableMeshComponent` copying `MM_Idle`) dynamically bends his knees with hips grounded to the board, leans into throttle/boost/braking, braces sideways into turns with the inside leg pressing deeper, spreads his arms for balance, wobbles near redline/low balance, and tracks his head forward down the board nose.
- **Canvas HUD:** Displays Gear, Speed, live mode tag, Wipeout counter, Pulse gauge (green sweet spot + redline zones), Energy Overload bar, Balance bar, center feedback banners, and control prompts.

## Status

The C++ editor target (`ProjectBluEditor Win64 Development`) compiles cleanly with the push-and-pull gear system, boost, high-speed balance/drifting, procedural rider animation, and tactical Canvas HUD. The full Chapter 3 coastal island, ordered gates, wave response, time trial loop, and final art/audio remain to be added.

Epic's installed Third Person template supplies the mannequin assets under `Content/Characters`. Unreal MCP is an experimental engine plugin enabled in the project. See the [Epic documentation](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor?lang=en-US).
