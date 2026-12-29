# HORUS Case

3D-printable case for the HORUS voice satellite (100 x 75 mm board). It is designed parametrically in SolidCraft, so you can change dimensions and re-export.

> The case was rebuilt from scratch in December 2026 (new SolidCraft file, everything is the right way up now). Print files and this README follow the new design. Renders will be added later.

## Files

| Path | Contents |
|---|---|
| [`Horus_Case.sc`](Horus_Case.sc) | Editable SolidCraft project. This is the source of everything else. |
| [`3mf/`](3mf/) | Print files, one per part (see below) |
| [`reference_models/`](reference_models/) | Part models used to fit the case. Only the M3x15 standoff is in the repo, the others are not (see [Reference models](#reference-models)). |
| [`../Board_STEP/ha-voice-satellite.step`](../Board_STEP/ha-voice-satellite.step) | Board model the case is fitted to |

Open `Horus_Case.sc` with [SolidCraft](https://github.com/tangency-labs/solidcraft). Export STEP, 3MF or STL from there for slicing or other CAD tools.

## Print files

> **Preliminary.** The case is still being changed. If a 3MF looks out of date compared to `Horus_Case.sc`, export a fresh file from the SolidCraft project.

| Part | 3MF | Material |
|---|---|---|
| Top half of the case | [`Top Case.3mf`](3mf/Top%20Case.3mf) | PETG or PLA |
| Foot (bottom plate) | [`Foot.3mf`](3mf/Foot.3mf) | PETG or PLA, same as the rest |
| Radar spacer | [`radar spacer.3mf`](3mf/radar%20spacer.3mf) | PETG or PLA |
| Modifier for the microphone openings | [`modifier.3mf`](3mf/modifier.3mf) | not printed, only used in the slicer (see below) |

The print files are 3MF (PrusaSlicer, Bambu Studio, OrcaSlicer, Cura). 3MF keeps units and scale. If your slicer cannot open 3MF, export STL from the SolidCraft project.

The foot is printed from the same material as the rest of the case. A TPU foot is not needed: a test print did not slide around on the table.

> **No foot without the radar spacer yet.** The current foot is made for the variant with the radar spacer. There is no foot for the case without the spacer at the moment.

## Microphone openings: modifier in the slicer

The top case needs a **modifier** in the slicer so that the infill is visible over the microphone openings. This lets the sound reach the microphones. The modifier is a separate file, [`modifier.3mf`](3mf/modifier.3mf), and it is **not part of `Top Case.3mf` yet**, so you have to add it yourself. It is centered, so it sits in the right place when it is imported together with the top case.

In OrcaSlicer there are two ways:

1. **Load as modifier.** Right-click the top case, choose **Add Modifier** and then **Load**, and select `modifier.3mf`. Check the position afterwards, because the loaded file may not land exactly where it was in the CAD.
2. **Import both as one object.** Import `Top Case.3mf` and `modifier.3mf` together as one object with several parts. Then right-click the modifier part, choose **Change type** and then **Modifier**. The position from the CAD stays as it is. This only works as long as you did **not** split the object into single objects ("Split to objects").

Then set the modifier so that the infill shows: for example no top layers over the openings (set the modifier's top shell layers to 0, and walls to 0 if the microphone holes are still closed in the preview). Check the slicer preview before you print.

## Parts you need besides the printed case

| Part | Notes |
|---|---|
| HORUS PCB | Current revision, 100 x 75 mm |
| 4x M3 heat-set inserts, **5.7 mm long** (CNC Kitchen standard) | Melted into the case with a soldering iron. The holes in the case are **4.6 mm**. The standoffs screw into them. |
| 4x M3x15 standoffs | Hex 5.5 mm, male/female with a 6 mm stud. They go in the four 3.2 mm corner holes. |
| M3 screws | Close the case. See [Hardware](#hardware) for the count. |
| HLK-LD2450 radar module (optional) | Hi-Link mmWave presence sensor. It sits in the radar spacer, see the radar section below. |
| 2x M2 heat-set inserts, **3 mm long** (optional) | For fixing the radar. Melted into the radar spacer. The holes are **3.2 mm** (CNC Kitchen M2x3). |
| 2x M2x5 screws (optional) | For the radar. They go through the radar board into the two M2 inserts. |
| Rotary encoder | EC11-style with push switch and knob, see the encoder section below |
| Cherry MX style switch | Mic-mute button, fits a 14 x 14 mm cut-out |

## Hardware

Because there is no foot for the case without the spacer yet, the case is built with the radar spacer. The radar module itself stays optional: the spacer also works without it.

| | With radar spacer |
|---|---|
| M3x15 standoffs | 4 |
| M3 screws | 8 |
| M2x5 screws | 2 (only with the radar) |

## Rotary encoder: shorten the legs

The encoder (EC11-style, 12 mm body) is mounted in the case and connected to the board with cables through the JST connector J202. It is **not** soldered to the PCB.

Before you solder the cables, **shorten the legs** of the encoder by about **5 to 6 mm**. The full-length legs are too long for the space in the case.

1. Cut about 5 to 6 mm off each leg with side cutters (the 5 pins: A, B, common and the two push-switch pins).
2. Solder the cables to the shortened legs.
3. Fit the encoder into the case, then plug the cable into J202 (A, B, SW, GND).

The shaft is used at about 12 mm above the bushing, so the case wall is sized for that. The knob comes with the encoder and is not printed.

> The EC11 model in `reference_models/` is a reference for the outline only. Real parts differ by a few tenths of a millimetre, so measure yours before printing.

## Radar (HLK-LD2450), optional

The radar module is optional. The case works fine without it, but it is always built with the **radar spacer**, a frame that sits between the top case and the foot.

The radar is fixed with **two M2x5 screws** into **two M2 heat-set inserts that are 3 mm long**. The inserts are melted into the radar spacer the same way as the M3 inserts (straight and flush, iron not too hot).

Things to keep in mind:

- **Distance and wall:** Keep the case wall in front of the radar flat and the same thickness over the whole antenna area, with no ribs, screw heads or logo embossing in front of it. Do not change the distance between the radar board and the wall, a different distance can make the signal worse (see the Hi-Link manual).
- **Material:** Use normal PETG or PLA. Do **not** use carbon fibre filled filament in front of the radar, it blocks the signal.
- **Radar spacer:** The spacer is a frame that is placed between the two case parts. It has tabs that sit over the standoff columns, so the holes line up with the case. It has ventilation holes.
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
| Material | PETG or PLA. PETG handles warm rooms better. |
| Layer height | 0.2 mm |
| Walls | 3 perimeters or more |
| Infill | 15 to 20 % |
| Supports | Check in the slicer preview, the cut-outs and the tabs of the radar spacer may need them |

Tips:
- Print a test piece for the Cherry MX hole and the encoder opening first.
- Print the top case and the foot flat on the bed.
- Black filament matches the black solder mask and silkscreen.

## Assembly

1. Solder the board and test it before closing the case.
2. Melt the four M3 heat-set inserts into the case with a soldering iron (straight and flush), let them cool, then screw the four standoffs into them.
3. Optional: melt the M2 inserts into the radar spacer and fix the radar with M2 screws.
4. Shorten the encoder legs, solder the cables, and mount the encoder and the mute switch.
5. Optional: plug the radar cable into J401.
6. Set the board into the case, put the radar spacer on it and close the case with the foot.

## Fit check

The case is fitted to the current board outline, including the indent on the right edge. If you change the PCB, re-export the board STEP and refit the case in SolidCraft.

## To do

- [ ] Foot for the case without the radar spacer
- [ ] Design a keycap for the Cherry MX mute switch

## License

The case is open source under [CC BY 4.0](LICENSE): you may use, modify, print, share and even sell it, as long as you credit Project HORUS.

This covers only the files in this folder. The PCB design is licensed separately (CC BY-NC-SA 4.0, see the main README).
