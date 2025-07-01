#ifndef PLAYERITEM_H
#define PLAYERITEM_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPropertyAnimation>
#include <QTimer>
#include <QPointF>

class PlayerItem : public QObject, public QGraphicsPixmapItem
{
  Q_OBJECT
  Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
  enum Direction // Enumeración de direcciones
  {
    Down = 0,
    Left = 1,
    Right = 2,
    Up = 3
  };

  explicit PlayerItem(QGraphicsItem *parent = nullptr);

  void loadSprites(const QString &baseName); // carga los sprites desde un directorio base

  void walkTo(qreal destX, qreal destY, int durationMs, Direction dir); // inicia una animación de movimiento

private slots:
  void onFrameTimeout(); // dispara cada vez que toca cambiar frame
  void onMoveFinished(); // disparado cuando acaba la animación de posición
  void onIdleTimeout();  // tras un retardo vuelve a idle

private:
  QVector<QPixmap> _frames[4]; // 0: down, 1:left, 2:right, 3:up
  QPixmap _idlePixmap;         // almacena el idle[0] actual
  QString _currentBase;
  Direction _currentDir;
  QPropertyAnimation *_moveAnim;
  QTimer *_frameTimer;
  QTimer *_idleTimer;
  int _curFrame;
};

#endif // PLAYERITEM_H
