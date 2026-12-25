// SPDX-License-Identifier: BSD-3-Clause
#pragma once

#include "tstroke.h"
#include "toonz/scriptbinding.h"
#include <vector>

namespace TScriptBinding {

class Stroke final : public Wrapper {
  Q_OBJECT
  std::vector<TThickPoint> m_points;
  TStrokeP m_stroke;
  int m_style = 1;

public:
  Stroke() = default;
  explicit Stroke(const TStroke &stroke);
  WRAPPER_STD_METHODS(Stroke)
  Q_PROPERTY(int pointCount READ pointCount)
  Q_PROPERTY(double length READ length)
  Q_PROPERTY(int style READ style WRITE setStyleProperty)
  int pointCount() const;
  double length() const;
  int style() const { return m_style; }
  void setStyleProperty(int id) { setStyle(id); }
  TStroke *stroke();

  Q_INVOKABLE QString toString() const;
  Q_INVOKABLE QJSValue addPoint(double x, double y, double thickness = 1.0);
  Q_INVOKABLE QJSValue addPoints(const QJSValue &points);
  Q_INVOKABLE QJSValue getPoint(int index);
  Q_INVOKABLE QJSValue build();
  Q_INVOKABLE QJSValue close();
  Q_INVOKABLE QJSValue setStyle(int id);
};

}  // namespace TScriptBinding
