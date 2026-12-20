# HORUS Case

3D-printable case for the HORUS voice satellite (100 x 75 mm board). It is designed parametrically in SolidCraft, so you can change dimensions and re-export.

## Overview

<p align="center">
  <img src="images/case_exploded.png" alt="Exploded view of the HORUS case with board, standoffs, encoder and mute switch" width="600">
</p>

Exploded view of the current design, rendered from [`case.step`](case.step). From top to bottom: top half of the case with the Cherry MX mute switch and the rotary encoder, the HORUS board on four M3x15 standoffs, the bottom cover, and the TPU foot. The parts are pulled apart vertically only; positions are as in the SolidCraft model.

<p align="center">
  <img src="images/case_parts.png" alt="The three printed parts of the HORUS case" width="500">
</p>

The three printed parts on their own: case top, bottom cover and TPU foot.

> These images show the current state of the design and will change as the case is updated.

## Files

| Path | Contents |
|---|---|
| [`HORUS_CASE.sc`](HORUS_CASE.sc) | Editable SolidCraft project. This is the source of everything else. |
| [`case.step`](case.step) | STEP export of the whole case, for other CAD tools |
| [`3mf/`](3mf/) | Print files, one per part (preliminary, see below) |
| [`images/`](images/) | Renders of the case used in this README |
| [`reference_models/`](reference_models/) | Part models used to fit the case. Only the M3x15 standoff is in the repo, the others are not (see [Reference models](#reference-models)). |
| [`../Board_STEP/ha-voice-satellite.step`](../Board_STEP/ha-voice-satellite.step) | Board model the case is fitted to |

Open `HORUS_CASE.sc` with [SolidCraft](https://github.com/tangency-labs/solidcraft). Export STEP, 3MF or STL from there for slicing or other CAD tools.

## Print files

> **Preliminary.** The 3MF files are early exports for test prints. The case is still being changed, so they may be out of date compared to `HORUS_CASE.sc`. If in doubt, export fresh files from the SolidCraft project.

| Part | 3MF | Material |
|---|---|---|
| Top half of the case | [`case_top.3mf`](3mf/case_top.3mf) | PETG or PLA |
| Bottom cover (without radar) | [`bottom_cover.3mf`](3mf/bottom_cover.3mf) | PETG or PLA |
| Foot | [`foot_tpu.3mf`](3mf/foot_tpu.3mf) | TPU |
| Radar adapter (optional) | [`radar_spacer.3mf`](3mf/radar_spacer.3mf) | PETG or PLA |
| Bottom cover for the radar adapter (optional) | [`radar_spacer_bottom_cover.3mf`](3mf/radar_spacer_bottom_cover.3mf) | PETG or PLA |

The print files are 3MF (PrusaSlicer, Bambu Studio, OrcaSlicer, Cura). 3MF keeps units and scale. If your slicer cannot open 3MF, export STL from the SolidCraft project.

With the radar adapter, print `radar_spacer_bottom_cover.3mf` **instead of** `bottom_cover.3mf`. The TPU foot is the same with and without the radar adapter.

## Parts you need besides the printed case

| Part | Notes |
|---|---|
| HORUS PCB | Current revision, 100 x 75 mm |
| 4x M3 heat-set inserts, **5.7 mm long** (CNC Kitchen standard) | Melted into the case with a soldering iron. The holes in the case are **4.6 mm**. The standoffs screw into them. |
| 4x M3x15 standoffs | Hex 5.5 mm, male/female with a 6 mm stud. They go in the four 3.2 mm corner holes. |
| 4x M3 screws | Close the case. See [Hardware](#hardware) for the count with the radar adapter. |
| HLK-LD2450 radar module (optional) | Hi-Link mmWave presence sensor. Needs the radar adapter, see the radar section below. |
| 4x additional M3 screws (only with the radar adapter) | The radar adapter needs four more M3 screws, so 8 in total. |
| 2x M2 heat-set inserts, **3 mm long** (optional) | For fixing the radar. Melted into the radar adapter. The holes are **3.2 mm** (CNC Kitchen M2x3). |
| 2x M2x5 screws (optional) | For the radar. They go through the radar board into the two M2 inserts. |
| Rotary encoder | EC11-style with push switch, see the encoder section below |
| Cherry MX style switch | Mic-mute button, fits a 14 x 14 mm cut-out |

## Hardware

How many standoffs and screws you need depends on whether you build in the radar adapter.

| | Without radar adapter | With radar adapter |
|---|---|---|
| M3x15 standoffs | 4 | 4 |
| M3 screws | 4 | 8 |
| M2x5 screws | 0 | 2 |

With the radar adapter you need **four more M3 screws** than without it, so 8 M3 screws in total, plus the two M2x5 screws for the radar.

## Rotary encoder: shorten the legs

The encoder (EC11-style, 12 mm body) is mounted in the case and connected to the board with cables through the JST connector J202. It is **not** soldered to the PCB.

Before you solder the cables, **shorten the legs** of the encoder by about **5 to 6 mm**. The full-length legs are too long for the space in the case.

1. Cut about 5 to 6 mm off each leg with side cutters (the 5 pins: A, B, common and the two push-switch pins).
2. Solder the cables to the shortened legs.
3. Fit the encoder into the case, then plug the cable into J202 (A, B, SW, GND).

The shaft is used at about 12 mm above the bushing, so the knob and the case wall are sized for that.

> The EC11 model in `reference_models/` is a reference for the outline only. Real parts differ by a few tenths of a millimetre, so measure yours before printing.

## Radar (HLK-LD2450), optional

The radar is optional. The case only takes the radar together with the **radar adapter** (the radar spacer). Without the adapter the radar cannot be built into this case, and the case works fine without a radar.

The radar is fixed with **two M2x5 screws** into **two M2 heat-set inserts that are 3 mm long**. The inserts are melted into the radar adapter the same way as the M3 inserts (straight and flush, iron not too hot). The screws are **5 mm** long. The adapter itself needs **four more M3 screws** than the case without it (8 in total, see [Hardware](#hardware)).

Things to keep in mind:

- **Distance to the wall:** The radar sits on two printed posts on the inside of the wall. The posts are 7 x 7 mm and 12.4 mm long, so the front of the radar board (the side with the antenna) is **12.4 mm** from the inside of the wall. This is one of the distances the Hi-Link manual recommends between antenna and wall. The posts are joined to the wall along their full length, so they print without supports. Do not shorten them: with a different distance the signal can get worse.
- **Wall in front of the radar:** The case wall in front of the module is about **1.4 mm** thick. At this thickness the radar sees through it with almost no loss. Keep the wall flat and the same thickness over the whole antenna area, with no ribs, screw heads or logo embossing in front of it.
- **Material:** Use normal PETG or PLA. Do **not** use carbon fibre filled filament in front of the radar, it blocks the signal.
- **Radar adapter:** The adapter is a frame that is simply placed between the two case parts. The adapter has tabs that sit over the standoff columns, so the holes line up with the case.
- **Updated adapter:** Added ventilation holes.
- **Own bottom cover:** With the radar adapter you use its own bottom cover, `radar_spacer_bottom_cover.3mf`, instead of the normal one. This makes the assembly easier. It has a small line as a marker that shows where to glue on the TPU foot. The TPU foot itself stays the same.
- **Printing the adapter:** Print it with the frame side down on the bed. The posts for the radar print without supports because they are joined to the wall along their full length. The **tabs at the standoff columns need supports**, so use support blockers in the slicer to put them only there.
- **Mounting:** The module has to sit firmly. Vibration disturbs the measurement, and it should not point at the speaker or at metal parts.
- **Connection:** The radar plugs into J401 on the board. The cable that comes with the module has to be re-crimped to a 4-pin JST-XH plug. Module TX goes to RADAR_RX on the board.

## Reference models

The case is fitted with the manufacturers' part models. Only the M3x15 standoff is in `reference_models/` in this repo. The other models are not redistributed because their licence is unclear. If you want to open or change the case in SolidCraft with all parts in place, download them yourself and put them in `hardware/case/reference_models/` (these folders are in `.gitignore`):

| Part | Where to get it |
|---|---|
| HLK-LD2450 radar | [Hi-Link folder](https://drive.google.com/drive/folders/1kTt0Z3hjKKrIF3OCIDGdwQ4KotDJ8SGA), file `HLK-LD2450--3D.zip`. Unpack to `reference_models/Radar/HLK-LD2450/`. |
| Cherry MX switch (`SW-TH_MX1A-11NW`) | KiCad 3D library, folder `CherryMX.3dshapes` |
| EC11 encoder (`SW-TH_EC11E15244G1`) | KiCad 3D library, folder `EC11.3dshapes` |

You only need these to edit the case. The print files in `3mf/` work without them.

## Mic-mute button

The mute switch uses a Cherry MX style hole: **14 x 14 mm**, in a plate about 1.5 mm thick. If your printer is tight, enlarge the hole by 0.1 mm. The switch should click into the plate without force.

## Light sensor

The VEML3235SL ambient light sensor sits at the bottom edge of the board, 15 mm from the left board edge (measured to the left edge of the part, board position X 118.25 mm, Y 115.25 mm in KiCad). It is a side-view part: it looks out sideways over the board edge, not up. The part is about 2.95 x 1.5 x 1.5 mm.

The case has an opening in front of the sensor, so it sees the room light with the case closed. The auto brightness and auto night mode of the LED ring depend on it. Keep the opening clear: do not cover it with a label or a coat of paint, and do not fill it with a light pipe that is dark or tinted.

If the readings look too dark with the case closed, raise the `multiply` factor of the Illuminance sensor in the firmware until it matches a lux meter.

## Logo embossing

The HORUS logo is available as filled vector shapes (SVG and DXF, 1 unit = 1 mm) so it can be embossed or engraved on the case. Use the filled version, not the outline one, otherwise the strokes have no area to extrude.

## Printing

These are starting points. Adjust them for your printer and check the first print against the board.

| Setting | Suggestion |
|---|---|
| Material | PETG or PLA for the case, TPU for the foot. PETG handles warm rooms better. |
| Layer height | 0.2 mm |
| Walls | 3 perimeters or more |
| Infill | 15 to 20 % |
| Supports | Check in the slicer preview, the cut-outs may need them |

Supports:
- The TPU foot (`foot_tpu.3mf`) needs **no supports**.
- The normal bottom cover (`bottom_cover.3mf`) currently **needs supports**.
- The bottom cover for the radar adapter (`radar_spacer_bottom_cover.3mf`) should print **without supports**. Check the slicer preview to be sure.

Tips:
- Print a test piece for the Cherry MX hole and the encoder opening first.
- Print the lid or bottom flat on the bed.
- Black filament matches the black solder mask and silkscreen.

## Assembly

1. Solder the board and test it before closing the case.
2. Melt the four M3 heat-set inserts into the case with a soldering iron (straight and flush), let them cool, then screw the four standoffs into them.
3. Optional, only with the radar adapter: melt the M2 inserts into the adapter and fix the radar with M2 screws. Close the case with the bottom cover for the radar adapter, not the normal one.
4. Shorten the encoder legs, solder the cables, and mount the encoder and the mute switch.
5. Optional: plug the radar cable into J401.
6. Set the board into the case and close it.

## Fit check

The case is fitted to the current board outline, including the notch at the top (antenna area) and the indent on the right edge. If you change the PCB, re-export the board STEP and refit the case in SolidCraft.

## To do

- [ ] Design a keycap for the Cherry MX mute switch

## License

The case is open source under [CC BY 4.0](LICENSE): you may use, modify, print, share and even sell it, as long as you credit Project HORUS.

This covers only the files in this folder. The PCB design is licensed separately (CC BY-NC-SA 4.0, see the main README).
