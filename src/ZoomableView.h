#ifndef ZOOMABLEVIEW_H
#define ZOOMABLEVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>
#include <QKeyEvent>

class ZoomableView : public QGraphicsView {
    Q_OBJECT
public:
    explicit ZoomableView(QGraphicsScene* scene, QWidget* parent = nullptr)
        : QGraphicsView(scene, parent),
          _minScale(0.5),    // 50%
          _maxScale(3.0)     // 300%
    {
        setDragMode(QGraphicsView::NoDrag);
        setFocusPolicy(Qt::StrongFocus);
        // Aseguramos escala sin suavizado (nearest‐neighbor)
        setRenderHint(QPainter::SmoothPixmapTransform, false);
    }

    void animateCenterOn(const QPointF &scenePoint, int duration = 300); // Animar el centrado en un punto

protected:
    void wheelEvent(QWheelEvent* event) override { // Manejo de zoom con rueda del ratón
        constexpr double step = 1.15;
        // Obtenemos el factor de escala actual (suponemos uniforme)
        double current = transform().m11();
        if (event->angleDelta().y() > 0) {
            // Zoom In, solo si no superamos maxScale
            if (current < _maxScale) {
                double factor = qMin(step, _maxScale / current);
                scale(factor, factor);
            }
        } else {
            // Zoom Out, solo si no bajamos de minScale
            if (current > _minScale) {
                double factor = qMin(step, current / _minScale);
                scale(1.0 / factor, 1.0 / factor);
            }
        }
    }

    void keyPressEvent(QKeyEvent* event) override { // Cambiar modo de arrastre con espacio
        if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
            setDragMode(dragMode() == QGraphicsView::NoDrag
                        ? QGraphicsView::ScrollHandDrag
                        : QGraphicsView::NoDrag);
        }
        QGraphicsView::keyPressEvent(event);
    }

private:
    double _minScale; // 50% de zoom mínimo
    double _maxScale; // 300% de zoom máximo
};

#endif // ZOOMABLEVIEW_H
