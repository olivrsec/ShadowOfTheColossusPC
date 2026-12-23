# Texture mods

Open **Textures → Select folder…** in the desktop launcher with the USA edition
(SCUS-97472). The native renderer supports packs on Linux and Windows with OpenGL
or Vulkan. PAL and the GS compatibility renderer use the original textures.
Changes take effect at the next launch. **Disable pack** keeps the pack files and
restores the original textures.

On Android, import packs in the app's own launcher. Follow the
[Android texture pack instructions](../PS2Recomp/android/README.md#texture-packs).

- **Native packs** use PNG and DDS files named with the port’s 16-digit texture
  IDs. To create a pack, enable **Export textures during gameplay**, visit the
  relevant areas, and choose **Open export folder**. Keep the filename and aspect
  ratio when editing the image. Each session exports up to 512 MiB of PNGs.
- **PCSX2 packs** can use the usual `SCUS-97472/replacements` layout, including
  nested folders. If the pack author or another player supplies a verified
  `texture-map.json` for your pack, place it in the matching folder of the
  extracted pack and select that folder. You can enable the pack without dumping
  textures. Keep the same folder layout relative to the map.

  To create a map, disable texture replacements in PCSX2 and dump the original
  textures from the USA disc. Enable texture export in the port and visit the same
  areas in both builds. Select the extracted pack and, when asked, choose the
  PCSX2 `dumps` directory. The importer compares dimensions
  and exact RGBA pixels after converting GS alpha to the port’s export range. It
  counts mapped, unmatched, ambiguous and skipped textures. Visit more areas and
  select the pack again to expand coverage. Ambiguous matches, cropped regions
  without an exact full-image match and standalone mip files are skipped.
  After mapping, choose **Export map…** in **Textures** to save a
  `texture-map.json` for other players using the same pack. The map holds the
  successfully matched IDs and relative paths. The export dialog starts in the
  folder you originally selected. Keep the map in a separate location while
  collecting more captures since the launcher uses a sidecar map when available.
- **Other packs** can provide a `texture-map.json` in the selected folder with
  verified native IDs and paths relative to the pack. Each ID can name one PNG or
  DDS, or an array containing both. Keep PNG and DDS files from this format in
  standard image alpha range for version 1. Exported PCSX2 maps use version 2
  with `"alpha": "gs"` to preserve the pack's transparency.

```json
{
  "version": 1,
  "serial": "SCUS-97472",
  "textures": {
    "0400123456789abc": "Environment/Stone.dds"
  }
}
```

The launcher caches the imported mapping locally and keeps the images in their
original pack folder. Images must retain the aspect ratio and fit within 4096 px
per dimension and 64 MiB per file. DDS support covers 2D BC1 (DXT1), BC2 (DXT3),
BC3 (DXT5) and BC7 (DX10), including supplied mip levels. The renderer generates
missing mip levels when enabled. For the same ID it tries PNG first, then DDS,
and uses the original texture if neither replacement loads.

