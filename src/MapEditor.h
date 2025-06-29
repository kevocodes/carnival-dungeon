#ifndef MAPEDITOR_H
#define MAPEDITOR_H

#include <QWidget>
#include <QSpinBox>
#include <QPushButton>
#include <QButtonGroup>
#include <QGraphicsScene>
#include <QVBoxLayout>
#include <QPointF>
#include <QEvent>
#include "ZoomableView.h"
#include "TriangularGrid.h"
#include "DisguiseUtils.h"

static constexpr int MAX_MAP_SIZE = 50;

class MapEditor : public QWidget {
    Q_OBJECT

public:
    explicit MapEditor(QWidget *parent = nullptr);

signals:
    void backToMenuRequested();

private slots:
    void newMap();
    void saveLevel();
    void loadLevel();
    void selectBrush(int id);
    void onViewportClick(const QPointF &scenePt);

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override;

private:
    enum Brush {
        B_Start,
        B_Goal,
        B_Base,
        B_Wall,
        B_ChangingWall,
        B_InactiveChangingWall,
        D_GiveKnight,
        D_GiveSkull,
        D_GiveTroll,
        D_GiveViking,
        D_ReqKnight,
        D_ReqSkull,
        D_ReqTroll,
        D_ReqViking
    };

    void buildPalette();
    void applyBrushToCell(TriangleCell *tc);
    void centerScene();

    // Layout controles
    QVBoxLayout    *ctrlLayout_;
    QSpinBox       *spinSize_;
    QPushButton    *btnNew_;
    QPushButton    *btnSave_;
    QPushButton    *btnLoad_;
    QPushButton    *btnResetZoom_;
    QPushButton    *btnBack_;
    QButtonGroup   *paletteGroup_;

    // Vista y escena
    QGraphicsScene *scene_;
    ZoomableView   *view_;

    // Estado del mapa
    TriangularGrid *grid_;
    Brush           currentBrush_;
};

#endif // MAPEDITOR_H
