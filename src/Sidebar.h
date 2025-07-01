#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>

#include "ScaleConfig.h"
#include "BatteryWidget.h"

class Sidebar : public QWidget
{
  Q_OBJECT
public:
  explicit Sidebar(QWidget *parent = nullptr);

  // Actualizar retrato (106×106 px originales)
  void setPortrait(const QPixmap &pm);
  // Actualizar barra de batería (0–100)
  void setBattery(int value);
  // Actualizar rango de batería (0–maxValue)
  void setBatteryRange(int maxValue);

signals:
  void solveRequested();     // Resuelve el laberinto
  void restartRequested();   // Reinicia el laberinto
  void loadRequested();      // Carga un laberinto desde un archivo
  void resetZoomRequested(); // Resetea el zoom de la vista
  void leaveRequested();     // Sale al menú principal

private:
  QLabel *portrait_;
  BatteryWidget *batteryBar_;
  QPushButton *btnSolve_, *btnRestart_, *btnLoad_, *btnResetZoom_, *btnLeave_;
};

#endif // SIDEBAR_H
