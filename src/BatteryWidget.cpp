#include "BatteryWidget.h"
#include <QPainter>
#include <QtMath>

static const QColor OK_COLOR = QColor(80, 160, 80, 200);     // verde suave con algo de transparencia
static const QColor WARN_COLOR = QColor(200, 100, 100, 200); // rojo apagado

BatteryWidget::BatteryWidget(QWidget *parent)
    : QWidget(parent),
      _frame(":/sprites/ui/btn_battery.png") // PNG del marco de la bateria
{
  // fijamos un tamaño por defecto; el Sidebar luego lo ajusta a 234×46
  setFixedSize(_frame.size());
}

// Establece el rango de la batería (mínimo y máximo)
void BatteryWidget::setRange(int minimum, int maximum)
{
  _min = minimum;
  _max = qMax(minimum + 1, maximum);
  if (_value < _min)
    _value = _min;
  if (_value > _max)
    _value = _max;
  update();
}

// Establece el valor actual de la batería
void BatteryWidget::setValue(int value)
{
  _value = qBound(_min, value, _max);
  update();
}

// Establece el umbral a partir del cual pinta en rojo
void BatteryWidget::setWarningThreshold(int threshold)
{
  _warnThreshold = threshold;
  update();
}

// Pintar el relleno de la batería
void BatteryWidget::paintEvent(QPaintEvent * /*event*/)
{
  QPainter p(this); // pintor para el widget
  // 1) dibujamos el marco completo, escalado a todo el widget
  p.drawPixmap(rect(), _frame);

  // 2) calculamos porcentaje 0.0–1.0
  double pct = (_value - _min) / double(_max - _min);

  // 3) elegimos color
  _fillColor = (_value <= _warnThreshold ? WARN_COLOR : OK_COLOR);

  // 4) calculamos rect interior para el "chunk"
  int W = width(), H = height();
  int innerW = W - PAD_L - PAD_R;
  int innerH = H - PAD_T - PAD_B;
  int chunkW = qRound(innerW * pct);
  QRect fillRect(PAD_L, PAD_T, chunkW, innerH);

  // 5) pintamos
  p.fillRect(fillRect, _fillColor);
}
