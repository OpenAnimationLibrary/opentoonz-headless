// SPDX-License-Identifier: BSD-3-Clause
#include "toonz/scriptbinding_palette.h"
#include "tcolorstyles.h"

namespace TScriptBinding {
namespace {
bool validColor(int r, int g, int b, int a) {
  return r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255 &&
         a >= 0 && a <= 255;
}
}  // namespace

WRAPPER_STD_CTOR_IMPL(Palette)

Palette::Palette() : m_palette(new TPalette()) {}

QString Palette::toString() const {
  return QString("Palette[%1 styles]").arg(styleCount());
}

QJSValue Palette::addPage(const QString &name) {
  m_palette->addPage(name.toStdWString());
  return self();
}

QJSValue Palette::addColor(int r, int g, int b, int a) {
  if (!validColor(r, g, b, a))
    return throwError(tr("Color components must be in range [0, 255]"));
  if (!pageCount()) m_palette->addPage(L"colors");
  int id = m_palette->addStyle(TPixel32(r, g, b, a));
  if (id < 0) return throwError(tr("Could not add style"));
  m_palette->getPage(pageCount() - 1)->addStyle(id);
  return QJSValue(id);
}

QJSValue Palette::setStyleColor(int index, int r, int g, int b, int a) {
  if (index < 0 || index >= styleCount())
    return throwError(tr("Style index %1 out of range").arg(index));
  if (!validColor(r, g, b, a))
    return throwError(tr("Color components must be in range [0, 255]"));
  TColorStyle *style = m_palette->getStyle(index);
  if (!style) return throwError(tr("Style is null"));
  style->setMainColor(TPixel32(r, g, b, a));
  return self();
}

QJSValue Palette::getStyleColor(int index) {
  if (index < 0 || index >= styleCount())
    return throwError(tr("Style index %1 out of range").arg(index));
  TColorStyle *style = m_palette->getStyle(index);
  if (!style) return throwError(tr("Style is null"));
  const TPixel32 color = style->getMainColor();
  QJSValue result = engine()->newObject();
  result.setProperty("r", int(color.r));
  result.setProperty("g", int(color.g));
  result.setProperty("b", int(color.b));
  result.setProperty("a", int(color.m));
  return result;
}
}  // namespace TScriptBinding
