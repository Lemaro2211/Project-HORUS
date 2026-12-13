# Contributing to HORUS

Thanks for taking a look. HORUS is a small hobby project, so there are no strict rules, but a few things make changes easier to review.

## Ways to help

- **Report a problem.** Open an issue. For board problems please tell me which revision you have (for example V3), what you built or measured, and what went wrong. A photo or a screenshot of the schematic or layout helps a lot.
- **Suggest an idea.** Open an issue and describe what you want to do with it. I would rather talk about it first than see a big pull request come out of nowhere.
- **Send a change.** Fork the repository, make your change on a branch and open a pull request against `main`.

## Hardware changes

- The board is designed in **KiCad 10**. Please do not open and save the files with an older version, because it can not read them again.
- Commit the schematic and the board together. A schematic change without the matching board update (or the other way round) is hard to review.
- Run ERC and DRC before you send a change. From the command line this is `kicad-cli pcb drc --refill-zones` for the board.
- Say in the pull request what changed and why, for example "moved R302 next to U301 pin 9 because of the loop area".
- Please do not reformat or re-annotate the whole design in the same commit as a real change.

## Case changes

- The case is made in [SolidCraft](https://github.com/tangency-labs/solidcraft) (`hardware/case/HORUS_CASE.sc`). If you use another CAD program, send the STEP file and describe the change.
- Export the matching 3MF and STL files and say which printer and material you tested with.

## Firmware changes

- ESPHome configuration lives in `firmware/esphome/`. Please test it on real hardware if you can and say so in the pull request.
- Never commit `secrets.yaml`. It is in `.gitignore` for a reason.
- The XMOS firmware lives in `firmware/xmos/`.

## No vendor models or datasheets

Please do not upload 3D models, symbols or datasheets that you got from a manufacturer or a model site. Their licenses often do not allow redistribution. Put them in `hardware/case/reference_models/` locally. Most of that folder is in `.gitignore`. The case README says where to download each model.

## Commit messages

Short and in English, in the style the repository already uses:

```
docs(hardware/case): add radar section
feat(hardware): add radar adapter
fix(hardware): correct copper zone nets
```

## Licenses

By sending a contribution you agree that it is published under the license of the folder it goes into:

| Folder | License |
|---|---|
| `hardware/` (KiCad files, BOM, docs) | CC BY-NC-SA 4.0 |
| `hardware/case/` | CC BY 4.0 |
| `firmware/` | MIT |

If you are not sure which one applies, ask in the pull request.

## Questions

Open an issue. I answer when I can, but this is a student project next to my studies, so it can take a few days.
