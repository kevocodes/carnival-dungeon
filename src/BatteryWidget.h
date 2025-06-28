#ifndef BATTERYWIDGET_H
#define BATTERYWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QColor>

class BatteryWidget : public QWidget {
  Q_OBJECT
public:
  explicit BatteryWidget(QWidget *parent = nullptr);

  // Rango de la batería (por ejemplo 0–50, 0–100, …)
  void setRange(int minimum, int maximum);
  // Valor actual
  void setValue(int value);
  // Umbral a partir del cual pinta en rojo
  void setWarningThreshold(int threshold);

protected:
  void paintEvent(QPaintEvent *event) override;

private:
  QPixmap   _frame;
  int       _min   = 0;
  int       _max   = 1;
  int       _value = 1;
  int       _warnThreshold = 20;
  QColor    _fillColor    = Qt::green;

  // padding interno (igual que el PNG)
  static constexpr int PAD_L = 9;
  static constexpr int PAD_R = 9;
  static constexpr int PAD_T = 9;
  static constexpr int PAD_B = 13;
};

#endif // BATTERYWIDGET_H
