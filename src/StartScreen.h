#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class StartScreen : public QWidget {
  Q_OBJECT
public:
  explicit StartScreen(QWidget *parent = nullptr);

signals:
  void playRequested();
  void mapEditorRequested();
};

#endif // STARTSCREEN_H
