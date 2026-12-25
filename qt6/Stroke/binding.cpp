// SPDX-License-Identifier: BSD-3-Clause
#include "toonz/scriptbinding_stroke.h"
#include <algorithm>
#include <cmath>

namespace TScriptBinding {

WRAPPER_STD_CTOR_IMPL(Stroke)

Stroke::Stroke(const TStroke &stroke)
    : m_stroke(new TStroke(stroke)), m_style(stroke.getStyle()) {}

QString Stroke::toString() const {
  return QString("Stroke[%1 points]").arg(pointCount());
}

int Stroke::pointCount() const {
  return m_stroke ? m_stroke->getControlPointCount() : int(m_points.size());
}

double Stroke::length() const {
  return m_stroke ? m_stroke->getLength() : 0.0;
}

QJSValue Stroke::addPoint(double x, double y, double thickness) {
  if (m_stroke) return throwError(tr("Cannot add points after build"));
  if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(thickness))
    return throwError(tr("Expected finite coordinates and thickness"));
  m_points.emplace_back(x, y, std::max(0.0, thickness));
  return self();
}

QJSValue Stroke::addPoints(const QJSValue &points) {
  if (m_stroke) return throwError(tr("Cannot add points after build"));
  if (!points.isArray()) return throwError(tr("Expected an array of points"));

  // Validate the entire batch before changing the stroke.
  std::vector<TThickPoint> pending;
  const quint32 count = points.property("length").toUInt();
  for (quint32 i = 0; i < count; ++i) {
    QJSValue p = points.property(i);
    if (!p.isArray()) return throwError(tr("Expected a point array"));
    QJSValue x = p.property(0u), y = p.property(1u), t = p.property(2u);
    if (!x.isNumber() || !y.isNumber() || (!t.isUndefined() && !t.isNumber()))
      return throwError(tr("Expected [x, y] or [x, y, thickness]"));
    const double width = t.isUndefined() ? 1.0 : t.toNumber();
    if (!std::isfinite(x.toNumber()) || !std::isfinite(y.toNumber()) ||
        !std::isfinite(width))
      return throwError(tr("Expected finite coordinates and thickness"));
    pending.emplace_back(x.toNumber(), y.toNumber(), std::max(0.0, width));
  }
  m_points.insert(m_points.end(), pending.begin(), pending.end());
  return self();
}

QJSValue Stroke::getPoint(int index) {
  if (index < 0 || index >= pointCount())
    return throwError(tr("Point index %1 out of range").arg(index));
  const TThickPoint p =
      m_stroke ? m_stroke->getControlPoint(index) : m_points[index];
  QJSValue result = engine()->newArray(3);
  result.setProperty(0u, p.x);
  result.setProperty(1u, p.y);
  result.setProperty(2u, p.thick);
  return result;
}

TStroke *Stroke::stroke() {
  if (!m_stroke && !m_points.empty()) {
    m_stroke = TStrokeP(new TStroke(m_points));
    m_stroke->setStyle(m_style);
    m_points.clear();
  }
  return m_stroke.getPointer();
}

QJSValue Stroke::build() {
  if (!stroke()) return throwError(tr("Cannot build an empty stroke"));
  return self();
}

QJSValue Stroke::close() {
  if (!stroke()) return throwError(tr("Cannot close an empty stroke"));
  m_stroke->setSelfLoop(true);
  return self();
}

QJSValue Stroke::setStyle(int id) {
  if (id < 0) return throwError(tr("Style ID must be nonnegative"));
  m_style = id;
  if (m_stroke) m_stroke->setStyle(id);
  return self();
}

}  // namespace TScriptBinding
