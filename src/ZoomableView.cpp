#include "ZoomableView.h"
#include <QVariantAnimation>
#include <QEasingCurve>

void ZoomableView::animateCenterOn(const QPointF &scenePoint, int duration)
{
    // 1) Punto central actual en coordenadas de escena
    QPointF start = mapToScene(viewport()->rect().center());

    // 2) Creamos la animación
    auto *anim = new QVariantAnimation(this);
    anim->setStartValue(start);
    anim->setEndValue(scenePoint);
    anim->setDuration(duration);
    anim->setEasingCurve(QEasingCurve::InOutQuad);

    // 3) Cada vez que cambie el valor, recenterizamos la vista
    connect(anim, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &v) {
                centerOn(v.toPointF());
            });

    // 4) Al terminar, nos borramos
    connect(anim, &QAbstractAnimation::finished, anim, &QObject::deleteLater);

    // 5) Arrancamos
    anim->start();
}
