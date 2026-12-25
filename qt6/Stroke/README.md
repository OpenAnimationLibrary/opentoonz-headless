# Stroke

Create a path in drawing coordinates and assign a style from [Palette](../Palette/README.md).

```javascript
var colors = new Palette();
var ink = colors.addColor(68, 24, 92);
var line = new Stroke();
line.addPoint(0, 0, 1).addPoints([[5, 10, 3], [10, 0, 1]]);
line.setStyle(ink).build();
var distance = line.length;
```

Before build(), pointCount and getPoint(i) refer to the input points. Indexes start at zero. Each point is [x, y, thickness]. Omit thickness for 1. Negative thickness becomes zero. An invalid batch adds no points.

After build(), pointCount and getPoint(i) describe the native control points. You can still change style by assigning line.style or calling setStyle(id). Adding more points throws. close() builds the stroke if necessary and sets the self-loop flag. Repeat the first point at the end when drawing a closed outline.

The initial binding leaves cap, join and miter controls for a later port. The [test](test.toonzscript) runs without a palette. See [build instructions](../README.md).
