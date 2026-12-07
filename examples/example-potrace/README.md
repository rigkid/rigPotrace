# example-potrace

Traces a synthetic circle raster through `PlotPipelineRegistry` using **rigPotrace**
(GPL-2.0-or-later).

```bash
cmake -S packs/rigPotrace/examples/example-potrace -B packs/rigPotrace/examples/example-potrace/build
cmake --build packs/rigPotrace/examples/example-potrace/build --target example-potrace potrace_smoke
./packs/rigPotrace/examples/example-potrace/build/bin/example-potrace --smoke
```
