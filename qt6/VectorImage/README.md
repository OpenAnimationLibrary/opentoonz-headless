# VectorImage

Combine a [Palette](../Palette/README.md) and a [Stroke](../Stroke/README.md) into a vector drawing.

```javascript
var colors = new Palette();
var ink = colors.addColor(68, 24, 92);
var path = new Stroke().addPoints([[0, 0, 1], [5, 10, 3], [10, 0, 1]]);
var drawing = new VectorImage();
drawing.setPalette(colors).addStroke(path.setStyle(ink));
var image = drawing.toImage();
```

- addStroke builds the path if needed and inserts a copy. Subsequent edits to path leave the drawing intact. Read strokeCount and use zero-based indexes.
- getStroke(i) returns an independent snapshot. It remains valid after removeStroke(i). This differs from the legacy wrapper which exposes the original stroke.
- setPalette shares the palette and checks existing stroke IDs. Call it before toImage(), which returns an Image wrapper sharing the vector drawing.
- findRegions() recomputes enclosed regions. Read regionCount afterward.

Grouping, fills, primitives and merging remain future work. The [test](test.toonzscript) checks ownership, conversion and error handling. See [build instructions](../README.md).
