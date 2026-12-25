# Palette

Use one palette to keep stroke style IDs consistent across a drawing.

```javascript
var colors = new Palette();
colors.addPage("Ink");
var purple = colors.addColor(68, 24, 92);
colors.setStyleColor(purple, 70, 25, 96, 192);
var rgba = colors.getStyleColor(purple);
```

- addPage(name) selects a new last page. addColor(r, g, b, a) uses the last page and creates one if needed. Its return value is a global style ID, independent of the page position.
- Channels are integers from 0 through 255. Alpha defaults to 255. getStyleColor(id) returns a snapshot with r, g, b and a fields.
- addPage and setStyleColor return the palette for chaining. Invalid style indexes and out-of-range channels throw.
- Read styleCount and pageCount before and after editing. Built-in styles can occupy the first IDs.

This first port covers solid colors. Style parameters, texture styles and reference images remain in the Qt 5 implementation. See [the executable example](test.toonzscript) and [build instructions](../README.md).
