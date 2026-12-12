# HORUS Case

3D-printable case for the HORUS voice satellite (100 x 75 mm board). It is designed parametrically in SolidCraft, so you can change dimensions and re-export.

## Files

| Path | Contents |
|---|---|
| [`HORUS_CASE.sc`](HORUS_CASE.sc) | Editable SolidCraft project. This is the source of everything else. |
| [`reference_models/`](reference_models/) | Part models used to fit the case: Cherry MX switch, EC11 rotary encoder, M3x15 standoff |
| [`../Board_STEP/ha-voice-satellite.step`](../Board_STEP/ha-voice-satellite.step) | Board model the case is fitted to |

Open `HORUS_CASE.sc` with [SolidCraft](https://github.com/tangency-labs/solidcraft). Export STEP or STL from there for slicing or other CAD tools.

## Parts you need besides the printed case

| Part | Notes |
|---|---|
| HORUS PCB | Current revision, 100 x 75 mm |
| 4x M3 heat-set inserts | Melted into the case with a soldering iron. The holes in the case are **4.6 mm**. The standoffs screw into them. |
| 4x M3x15 standoffs | Hex 5.5 mm, male/female with a 6 mm stud. They go in the four 3.2 mm corner holes. |
| Rotary encoder | EC11-style with push switch, see the encoder section below |
| Cherry MX style switch | Mic-mute button, fits a 14 x 14 mm cut-out |
| 433 MHz antenna | Connects to the U.FL connector J401 |

## Rotary encoder: shorten the legs

The encoder (EC11-style, 12 mm body) is mounted in the case and connected to the board with cables through the JST connector J202. It is **not** soldered to the PCB.

Before you solder the cables, **shorten the legs** of the encoder by about **5 to 6 mm**. The full-length legs are too long for the space in the case.

1. Cut about 5 to 6 mm off each leg with side cutters (the 5 pins: A, B, common and the two push-switch pins).
2. Solder the cables to the shortened legs.
3. Fit the encoder into the case, then plug the cable into J202 (A, B, SW, GND).

The shaft is used at about 12 mm above the bushing, so the knob and the case wall are sized for that.

> The EC11 model in `reference_models/` is a reference for the outline only. Real parts differ by a few tenths of a millimetre, so measure yours before printing.

## Mic-mute button

The mute switch uses a Cherry MX style hole: **14 x 14 mm**, in a plate about 1.5 mm thick. If your printer is tight, enlarge the hole by 0.1 mm. The switch should click into the plate without force.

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
| Supports | Check in the slicer preview, the cut-outs may need them |

Tips:
- Print a test piece for the Cherry MX hole and the encoder opening first.
- Print the lid or bottom flat on the bed.
- Black filament matches the black solder mask and silkscreen.

## Assembly

1. Solder the board and test it before closing the case.
2. Melt the four M3 heat-set inserts into the case with a soldering iron (straight and flush), let them cool, then screw the four standoffs into them.
3. Shorten the encoder legs, solder the cables, and mount the encoder and the mute switch.
4. Plug in the antenna at J401 and route the cable so it does not press on the board.
5. Set the board into the case and close it.

## Fit check

The case is fitted to the current board outline, including the notch at the top (antenna area) and the indent on the right edge. If you change the PCB, re-export the board STEP and refit the case in SolidCraft.

## To do

- [ ] Design an encoder knob (fits the shortened EC11 shaft, 6 mm flatted)
- [ ] Design a keycap for the Cherry MX mute switch
- [ ] Choose the M3 heat-set inserts and note their length in this README (the hole is 4.6 mm)

## License

The case is open source under [CC BY 4.0](LICENSE): you may use, modify, print, share and even sell it, as long as you credit Project HORUS.

This covers only the files in this folder. The PCB design is licensed separately (CC BY-NC-SA 4.0, see the main README).
