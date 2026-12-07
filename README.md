# rigPotrace

Potrace bitmap-to-vector leaf pack over `CWorkingRaster` to `CPaths` (CODE ONLY).

Registers `ecs::PlotFinderType::Potrace` on `plot::PlotPipelineRegistry` in `setup()`.
Direct callers can also invoke `rigkit::potrace::runPotrace(...)`.

## License

**GPL-2.0-or-later.** Vendors [Potrace](http://potrace.sourceforge.net/) by Peter Selinger
(`third_party/potrace/`). Apps that link `rigPotrace` must meet GPL-2.0-or-later obligations for
that binary. Keep `rigPlotFinders` (MIT) separate so MIT apps do not pull GPL transitively.

## Example and smoke

```bash
cmake -S packs/rigPotrace/examples/example-potrace -B packs/rigPotrace/examples/example-potrace/build
cmake --build packs/rigPotrace/examples/example-potrace/build --target example-potrace potrace_smoke
./packs/rigPotrace/examples/example-potrace/build/bin/example-potrace --smoke
```

Headless unit smoke: `tools/potrace_smoke.cpp`.
