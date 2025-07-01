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

static constexpr int MAX_MAP_SIZE = 25; // Tamaño máximo del mapa

class MapEditor : public QWidget
{
  Q_OBJECT

public:
  explicit MapEditor(QWidget *parent = nullptr);

public slots:
  void resetEditor(); // Reinicia el editor, limpiando la escena y el grid

signals:
  void backToMenuRequested(); // Señal para regresar al menú principal

private slots:
  void newMap();                                // Crea un nuevo mapa con el tamaño especificado
  void saveLevel();                             // Guarda el nivel actual en un archivo
  void loadLevel();                             // Carga un nivel desde un archivo
  void selectBrush(int id);                     // Selecciona un brush por su ID
  void onViewportClick(const QPointF &scenePt); // Maneja los clicks en el viewport
  void onBackClicked();                         // Maneja el evento de clic en el botón "Atrás"

protected:
  bool eventFilter(QObject *obj, QEvent *ev) override; // Filtro de eventos para manejar clicks en el viewport

private:
  enum Brush // Enumeración de tipos de brush
  {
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
    D_GiveWizard,
    D_ReqKnight,
    D_ReqSkull,
    D_ReqTroll,
    D_ReqViking,
    D_ReqWizard,
  };

  void buildPalette();                     // Construye la paleta de brushes
  void applyBrushToCell(TriangleCell *tc); // Aplica el brush actual a la celda especificada
  void centerScene();                      // Centra la escena en el área ocupada por los items

  // Layout controles
  QVBoxLayout *ctrlLayout_;
  QSpinBox *spinSize_;
  QPushButton *btnNew_;
  QPushButton *btnSave_;
  QPushButton *btnLoad_;
  QPushButton *btnResetZoom_;
  QPushButton *btnBack_;
  QButtonGroup *paletteGroup_;

  // Vista y escena
  QGraphicsScene *scene_;
  ZoomableView *view_;

  // Estado del mapa
  TriangularGrid *grid_;
  Brush currentBrush_;
};

#endif // MAPEDITOR_H
