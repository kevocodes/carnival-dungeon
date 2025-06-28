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
  void solveRequested();
  void restartRequested();
  void loadRequested();
  void resetZoomRequested();
  void leaveRequested();

private:
  QLabel *portrait_;
  BatteryWidget *batteryBar_;
  QPushButton *btnSolve_, *btnRestart_, *btnLoad_, *btnResetZoom_, *btnLeave_;

  // recalcula el stylesheet de batteryBar_ según su tamaño actual
  void applyBatteryStyle(const QString &chunkColor);
};

#endif // SIDEBAR_H
