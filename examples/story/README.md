# story

![preview](img/preview.png)

Seeded `rig.story.*` PODs: named styles, a flow of paragraphs, and a table.

```bash
cmake -S . -B build
cmake --build build --target story
./build/bin/story
```

Preview capture (optional): set `RIGKIT_CAPTURE_PREVIEW=1` before running; PNG lands in `build/bin/data/export/`.
