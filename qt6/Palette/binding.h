// SPDX-License-Identifier: BSD-3-Clause
#pragma once

#include "tpalette.h"
#include "toonz/scriptbinding.h"

namespace TScriptBinding {

// Internal to toonzlib. JavaScript owns the wrapper, images retain the palette.
class Palette final : public Wrapper {
  Q_OBJECT
  TPaletteP m_palette;

public:
  Palette();
  WRAPPER_STD_METHODS(Palette)
  Q_PROPERTY(int styleCount READ styleCount)
  Q_PROPERTY(int pageCount READ pageCount)
  int styleCount() const { return m_palette->getStyleCount(); }
  int pageCount() const { return m_palette->getPageCount(); }
  TPalette *palette() const { return m_palette.getPointer(); }

  Q_INVOKABLE QString toString() const;
  Q_INVOKABLE QJSValue addPage(const QString &name);
  Q_INVOKABLE QJSValue addColor(int r, int g, int b, int a = 255);
  Q_INVOKABLE QJSValue setStyleColor(int index, int r, int g, int b, int a = 255);
  Q_INVOKABLE QJSValue getStyleColor(int index);
};

}  // namespace TScriptBinding
