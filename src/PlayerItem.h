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
  enum Direction
  {
    Down = 0,
    Left = 1,
    Right = 2,
    Up = 3
  };

  explicit PlayerItem(QGraphicsItem *parent = nullptr);

  // baseName: e.g. "main_character" o "knight"
  void loadSprites(const QString &baseName);

  // Mueve de forma interpolada y anima frames
  void walkTo(qreal destX, qreal destY, int durationMs, Direction dir);

private:
  QVector<QPixmap> _frames[4];
  QPropertyAnimation *_moveAnim;
  QTimer *_frameTimer;
  int _curFrame;
};

#endif // PLAYERITEM_H
