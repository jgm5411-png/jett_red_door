# Board Mechanics Reference

Reference for `ABluBoardPawn` (`Source/ProjectBlu/BluBoardPawn.h`, `BluBoardPawn.cpp`), `ABluBoardHUD` (`Source/ProjectBlu/BluBoardGameMode.cpp`), and `Config/DefaultInput.ini`.

## Controls Mapping

| Input Action / Axis | Keyboard | Xbox | Binding |
|---|---|---|---|
| `BoardThrottle` | `W` | `Gamepad_RightTriggerAxis` | Analog 0..1 |
| `BoardBrake` | `S` | `Gamepad_LeftTriggerAxis` | Analog 0..1 |
| `BoardSteer` | `A` (-1) / `D` (+1) | `Gamepad_LeftX` | Analog -1..1 |
| `BoardBoost` | `F` | `Gamepad_FaceButton_Left` (`X`) | Hold |
| `BoardShiftUp` | `E` | `Gamepad_RightShoulder` (`RB`) | Press |
| `BoardShiftDown` | `Q` | `Gamepad_LeftShoulder` (`LB`) | Press |
| `BoardDrift` | `SpaceBar`, `LeftShift` | `Gamepad_FaceButton_Right` (`B`) | Hold |
| `BoardReset` | `R` | `Gamepad_FaceButton_Bottom` (`A`) | Press |

## Stick-Shift Gears (Push & Pull)

| Gear | Floor Speed | Top Speed | Approx. Band (km/h) | Accel Mult |
|---|---:|---:|---|---:|
| 1 | `0 cm/s` | `1100 cm/s` | 0 – 40 km/h | `1.25×` |
| 2 | `720 cm/s` | `1750 cm/s` | 26 – 63 km/h | `1.05×` |
| 3 | `1320 cm/s` | `2450 cm/s` | 48 – 88 km/h | `0.90×` |
| 4 | `1950 cm/s` | `3150 cm/s` | 70 – 113 km/h | `0.78×` |

- **Pulse (0–100%):**
  - Holding throttle builds Pulse faster toward the top of the current gear and while boosting.
  - Holding partial analog throttle (`< 75%`, without Boost) settles Pulse automatically inside the green sweet spot (`60–85%`).
  - Releasing throttle drops Pulse smoothly (`46%/s`, or `95%/s` while braking).
- **Upshift Outcomes (`E` / `RB`):**
  - **Early (`< 45%`):** shifts up, Pulse drops to `20%`, speed `× 0.88`.
  - **Good (`45–59%`):** shifts up, Pulse `34%`, Overload `-12`, speed `+90 cm/s`.
  - **Perfect Sync (`60–85%`):** shifts up, Pulse `40%`, Overload `-28`, Balance `+14`, Energy `+10`, speed `+240 cm/s`, `0.7s` Sync Burst.
  - **Rough / Redline (`> 85%`):** shifts up, Pulse `56%`, Overload `+10`, Balance `-12`.
- **Downshifting (`Q` / `LB`):** drops a gear, lifts Pulse to stay in torque range, cools Overload `-10`, caps speed near gear ceiling. Gentle auto-downshift triggers below `72%` of the current gear's floor speed.
- **Energy Overload (0–100%):**
  - Builds while holding throttle above `85%` Pulse (scaled by `RedlineBuildRate`) and during Boost (`+BoostOverloadRate`).
  - Cools when below redline (`OverloadCoolRate × 1.35` when coasting, `× 0.65` in sweet spot).
  - Hits `100%` → **Energy Overload Wipeout**.

## Boost (`X` / `F`)

- Active when held with `Throttle > 0.1`, `Brake < 0.1`, `!bBoostLocked`, and not wiped out.
- Adds `+420 cm/s` (`BoostSpeedBonus`) above the current gear ceiling, `1.45×` acceleration, `+0.34` Pulse rev rate, and `+26/s` Overload (`BoostOverloadRate`).
- Locks (`bBoostLocked = true`) when `Overload >= 75` or `Balance <= 25`.

## Balance & Drifting

- **High-speed un-drifted turning:** Above `HighSpeedTurnThreshold` (`1150 cm/s` ≈ 41 km/h), lateral stress scales up with speed and steering magnitude (up to `68/s` Balance drain at `2550+ cm/s` full steer).
- **Drift / Carve (`B` / `Space` / `Left Shift`):**
  - Engages when `Speed > 600 cm/s` and `|Steer| > 0.08`.
  - Turn rate multiplies by `1.38×` while `VelocityDir` lags behind `Forward` (grip rate `2.4` vs `9.5`) for a real slip angle.
  - Balance drain drops sharply; easing throttle below `65%` mid-drift **recovers Balance at `+14/s`**.
  - Releasing after `≥ 0.45s` while out of redline and above `25%` Balance triggers **Carve Boost** (`+190 cm/s`, `+9` Balance, `-10` Overload).
- **Straight recovery:** `+18/s` Balance (`+4/s` while in redline).
- **Blocking collisions:** Speed `× 0.45`, Balance `-28`, Overload `+12` (triggers **Impact Wipeout** if Balance hits `0`).

## Wipeout & Recovery

- Triggers on Overload `100%`, Balance `0%`, or fatal collision.
- Lasts `1.4s` (`WipeoutDuration`): rapid water drag, visible wobble/roll, locks throttle/shift inputs, then recovers into Gear 1 with Balance `78%`, Overload `0%`, Pulse `18%`, and `1.0s` grace period.

## Procedural Rider Stance (`UpdateRiderPose`)

- Hidden `USkeletalMeshComponent` (`MannySource`) ticks `MM_Idle` for natural breathing.
- Visible `UPoseableMeshComponent` (`Manny`) copies that pose each frame and applies top-down **Component Space** bone adjustments (`pelvis`, `thigh_l/r`, `calf_l/r`, `foot_l/r`, `spine_01..03`, `neck_01`, `head`, `upperarm_l/r`, `lowerarm_l/r`):
  - Exact leg-shortening pelvis drop (`84 * (1 - cos(kneeAngle))`) keeps boots planted on the deck.
  - Inside leg bends deeper while turning/carving.
  - Torso leans forward with throttle/boost, back on brake, and laterally into turns.
  - Arms widen as speed, turn angle, drift, or instability increases.
  - Subtle wobble shake when `Balance < 55%`, in redline, or wiping out.
  - Sideways `-65°` stance with head counter-rotated to track down the board nose and into turns.

## Tunable Properties (`Board|Tuning`)

Exposed on `ABluBoardPawn` for C++ or Blueprint subclass tuning:

- Core: `CruiseSpeed`, `BoostSpeed`, `Acceleration`, `TurnRate`, `HoverHeight`
- Shift: `MaxGear`, `SweetSpotMin`, `SweetSpotMax`, `RedlineBuildRate`, `OverloadCoolRate`
- Boost: `BoostSpeedBonus`, `BoostOverloadRate`
- Drift & Wipeout: `HighSpeedTurnThreshold`, `UnDriftedTurnBalanceDrain`, `DriftTurnMultiplier`, `DriftMinSpeed`, `WipeoutDuration`
