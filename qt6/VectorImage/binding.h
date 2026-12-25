// SPDX-License-Identifier: BSD-3-Clause
#pragma once

#include "tvectorimage.h"
#include "toonz/scriptbinding.h"

namespace TScriptBinding {

class VectorImage final : public Wrapper {
  Q_OBJECT
  TVectorImageP m_image;

public:
  VectorImage();
  WRAPPER_STD_METHODS(VectorImage)
  Q_PROPERTY(int strokeCount READ strokeCount)
  Q_PROPERTY(int regionCount READ regionCount)
  int strokeCount() const { return int(m_image->getStrokeCount()); }
  int regionCount() const { return int(m_image->getRegionCount()); }

  Q_INVOKABLE QString toString() const;
  Q_INVOKABLE QJSValue setPalette(const QJSValue &value);
  Q_INVOKABLE QJSValue addStroke(const QJSValue &value);
  Q_INVOKABLE QJSValue getStroke(int index);
  Q_INVOKABLE QJSValue removeStroke(int index);
  Q_INVOKABLE QJSValue findRegions();
  Q_INVOKABLE QJSValue toImage();
};

}  // namespace TScriptBinding
