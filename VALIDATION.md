# Website validation — December 3, 2026

- Zensical 0.1.5 strict clean build: passed, no build issues.
- 92 generated HTML pages; 12,037 local link/resource/fragment checks: no errors.
- All 52 public runtime/editor headers represented; 879 reflected declarations
  indexed. Source header hashes matched at the final build. Public reflected
  function/property description extraction had no gaps; some type declarations
  have no source comment and are explicitly labelled. This is source coverage,
  not semantic verification or a complete C++ parser.
- Local desktop/API/mobile screenshots inspected. No mobile home-page overflow.
- Published site returned HTTP 200 and the expected homepage in headless Chrome.
- Live search for `SetVoxelBlockAt` returned results and opened
  `/reference/runtime/vwvworldactor/?h=SetVoxelBlockAt#avwvworldactor-setvoxelblockat`.
- Live browser check: no page exceptions, no mobile home-page overflow.

No Unreal compilation or gameplay tests were required or run for this website task.
The source/published package distinction is documented on the site's validation page.
GitHub Pages uses `main:/docs`; this repository contains documentation only.
