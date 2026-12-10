## CAD source

The case is designed in [SolidCraft](https://github.com/tangency-labs/solidcraft), an open-source parametric 3D CAD application.

- Source file: [`HORUS_CASE.sc`](HORUS_CASE.sc), open it with SolidCraft
- Board model for fitting: [`../Board_STEP/ha-voice-satellite.step`](../Board_STEP/ha-voice-satellite.step)# Case

3D files for the HORUS case.

| Folder | Contents |
|---|---|
| [`solidcraft/`](solidcraft/) | Editable SolidCraft project (source of all other files) |
| [`step/`](step/) | STEP export for other CAD tools |
| [`print/`](print/) | STL / 3MF files ready for slicing |

## Printing

- Material: _fill in (for example PLA or PETG)_
- Layer height: _fill in_
- Supports: _fill in_
- Fits the 100 x 75 mm board. The board STEP model is in [`docs/3d/`](../../docs/3d/project-horus.step).

## License

The case is **open source** under [CC BY 4.0](LICENSE): you may use, modify, print, share and even sell it, as long as you credit Project HORUS.

Note: this license covers only the case files in this folder. The PCB design is licensed separately (CC BY-NC-SA 4.0, see the main README).
