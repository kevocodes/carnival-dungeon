#include "PlayerItem.h"
#include "AssetManager.h"

PlayerItem::PlayerItem(QGraphicsItem* parent)
  : QObject(nullptr),
    QGraphicsPixmapItem(parent),
    _moveAnim(new QPropertyAnimation(this, "pos")),
    _frameTimer(new QTimer(this)),
    _curFrame(0)
{
    _frameTimer->setInterval(100);
    connect(_frameTimer, &QTimer::timeout, this, [&](){
        auto& v = _frames[_curFrame % 4];
        if (!v.isEmpty())
            setPixmap(v[_curFrame++ % v.size()]);
    });
}

void PlayerItem::loadSprites(const QString& baseName) {
    // Idle = first down frame
    _frames[Down] = AssetManager::characterFrames(baseName + "_iddle");
    setPixmap(_frames[Down][0]);

    // walk_*
    auto loadDir = [&](Direction d, const QString& dir){
        _frames[d] = AssetManager::characterFrames(baseName + "_walk_" + dir);
    };
    loadDir(Down,  "down");
    loadDir(Left,  "left");
    loadDir(Right, "right");
    loadDir(Up,    "up");
}

void PlayerItem::walkTo(qreal x, qreal y, int duration, Direction dir) {
    _moveAnim->stop();
    _moveAnim->setDuration(duration);
    _moveAnim->setStartValue(pos());
    _moveAnim->setEndValue(QPointF(x,y));
    _moveAnim->start();

    _curFrame = 0;
    _frameTimer->start(duration / (_frames[dir].size()>1 ? _frames[dir].size() : 1));

    connect(_moveAnim, &QPropertyAnimation::finished, this, [=](){
        _frameTimer->stop();
        setPixmap(_frames[dir][0]);
    });
}