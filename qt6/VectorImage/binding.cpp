// SPDX-License-Identifier: BSD-3-Clause
#include "toonz/scriptbinding_vectorimage.h"
#include "toonz/scriptbinding_image.h"
#include "toonz/scriptbinding_palette.h"
#include "toonz/scriptbinding_stroke.h"
#include <memory>

namespace TScriptBinding {

WRAPPER_STD_CTOR_IMPL(VectorImage)

VectorImage::VectorImage() : m_image(new TVectorImage()) {}

QString VectorImage::toString() const {
  return QString("VectorImage[%1 strokes, %2 regions]")
      .arg(strokeCount()).arg(regionCount());
}

QJSValue VectorImage::setPalette(const QJSValue &value) {
  auto *colors = cast<Palette>(value);
  if (!colors) return throwError(tr("Expected a Palette"));
  for (int i = 0; i < strokeCount(); ++i) {
    int id = m_image->getStroke(i)->getStyle();
    if (id < 0 || id >= colors->styleCount())
      return throwError(tr("Palette lacks style %1").arg(id));
  }
  m_image->setPalette(colors->palette());
  return self();
}

QJSValue VectorImage::addStroke(const QJSValue &value) {
  auto *source = cast<Stroke>(value);
  if (!source) return throwError(tr("Expected a Stroke"));
  if (m_image->getPalette() &&
      source->style() >= m_image->getPalette()->getStyleCount())
    return throwError(tr("Palette lacks style %1").arg(source->style()));
  TStroke *stroke = source->stroke();
  if (!stroke) return throwError(tr("Cannot add an empty stroke"));
  // TVectorImage assumes ownership only on successful insertion.
  auto copy = std::make_unique<TStroke>(*stroke);
  if (m_image->addStroke(copy.get()) < 0)
    return throwError(tr("Stroke was rejected"));
  copy.release();
  return self();
}

QJSValue VectorImage::getStroke(int index) {
  if (index < 0 || index >= strokeCount())
    return throwError(tr("Stroke index %1 out of range").arg(index));
  // A retained script object must survive removal of the original.
  return create(new Stroke(*m_image->getStroke(index)));
}

QJSValue VectorImage::removeStroke(int index) {
  if (index < 0 || index >= strokeCount())
    return throwError(tr("Stroke index %1 out of range").arg(index));
  m_image->deleteStroke(index);
  return self();
}

QJSValue VectorImage::findRegions() {
  m_image->findRegions();
  return self();
}

QJSValue VectorImage::toImage() {
  if (!m_image->getPalette()) return throwError(tr("Call setPalette first"));
  return create(new Image(TImageP(m_image.getPointer())));
}

}  // namespace TScriptBinding
