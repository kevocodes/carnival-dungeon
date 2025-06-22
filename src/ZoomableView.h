#ifndef ZOOMABLEVIEW_H
#define ZOOMABLEVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>
#include <QKeyEvent>

class ZoomableView : public QGraphicsView {
    Q_OBJECT
public:
    explicit ZoomableView(QGraphicsScene* scene, QWidget* parent = nullptr)
        : QGraphicsView(scene, parent)
    {
        setDragMode(QGraphicsView::NoDrag);
        setFocusPolicy(Qt::StrongFocus);
    }

protected:
    // Zoom con rueda
    void wheelEvent(QWheelEvent* event) override {
        constexpr double factor = 1.15;
        if (event->angleDelta().y() > 0)
            scale(factor, factor);
        else
            scale(1.0 / factor, 1.0 / factor);
    }

    // Toggle de pan con Space
    void keyPressEvent(QKeyEvent* event) override {
        if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
            // Si estamos en NoDrag, pasamos a ScrollHandDrag y viceversa
            setDragMode(dragMode() == QGraphicsView::NoDrag
                        ? QGraphicsView::ScrollHandDrag
                        : QGraphicsView::NoDrag);
        }
        // Llamamos a la implementación base para otros keys
        QGraphicsView::keyPressEvent(event);
    }
};

#endif // ZOOMABLEVIEW_H
