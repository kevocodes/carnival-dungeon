#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <QObject>
#include <QSoundEffect>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QMap>
#include <QUrl>

/// Identificadores de efectos de sonido
enum class Sfx
{
  Accept,
  Cancel,
  Select,
  Alert,
  Put,
  Move,
  GrabDisguise,
  GameOver,
  Win,
};

/// Identificadores de playlists de música
enum class MusicMood
{
  MainMenu,
  Game,
  Editor,
};

struct SoundConfig
{
  static qreal sfxVolume() { return 0.8; }   // volumen por defecto SFX (0.0–1.0)
  static qreal musicVolume() { return 0.5; } // volumen por defecto Música
};

class SoundManager : public QObject
{
  Q_OBJECT

private:
  bool m_muted = false;

public:
  static SoundManager &instance();

  // --- Efectos de sonido ---
  void preloadAllSfx(); // pre-carga todos los buffers
  void playSfx(Sfx id);
  void playBlockingSfx(Sfx id);

  // --- Música de fondo ---
  void setMusicVolume(qreal v);
  qreal musicVolume() const;
  void playMusic(MusicMood mood);
  void stopMusic();
  void pauseMusic();
  void resumeMusic();

  // -- Controles de silencio ---
  void setMuted(bool on);
  bool isMuted() const;
  void toggleMute();

private:
  explicit SoundManager(QObject *parent = nullptr);
  void initSfx();
  void initPlaylists();

  QMap<Sfx, QSoundEffect *> m_sfxMap;
  QMap<MusicMood, QMediaPlaylist *> m_playlists;

  QMediaPlayer *m_musicPlayer;
};

#endif // SOUND_MANAGER_H
