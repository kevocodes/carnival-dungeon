#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QSoundEffect>

class StartScreen : public QWidget
{
  Q_OBJECT
public:
  explicit StartScreen(QWidget *parent = nullptr);

signals:
  void playRequested(); // Señal para iniciar el juego
  void mapEditorRequested(); // Señal para abrir el editor de mapas
  
protected:
  void resizeEvent(QResizeEvent *ev) override; // Maneja el cambio de tamaño de la ventana

private slots:
  void onToggleMute(); // Cambia el estado de silencio

private:
  QPushButton *btnMute_;
};

#endif // STARTSCREEN_H
