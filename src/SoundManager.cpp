#include "SoundManager.h"
#include <QCoreApplication>

// Singleton de SoundManager
SoundManager &SoundManager::instance()
{
  static SoundManager mgr;
  return mgr;
}

SoundManager::SoundManager(QObject *parent)
    : QObject(parent),
      m_musicPlayer(new QMediaPlayer(this))
{
  initSfx();
  initPlaylists();

  m_musicPlayer->setVolume(int(SoundConfig::musicVolume() * 100));
  m_musicPlayer->setPlaylist(nullptr);
}

// Inicializa los efectos de sonido
void SoundManager::initSfx()
{
  auto makeEffect = [&](Sfx id, const QString &path)
  {
    auto *fx = new QSoundEffect(this);
    fx->setSource(QUrl(path));
    fx->setVolume(SoundConfig::sfxVolume());
    m_sfxMap[id] = fx;
  };

  // Aquí pones las rutas qrc de tus .wav/.ogg
  makeEffect(Sfx::Accept, QLatin1String("qrc:/sounds/sfx/accept.wav"));
  makeEffect(Sfx::Cancel, QLatin1String("qrc:/sounds/sfx/cancel.wav"));
  makeEffect(Sfx::Select, QLatin1String("qrc:/sounds/sfx/select.wav"));
  makeEffect(Sfx::Alert, QLatin1String("qrc:/sounds/sfx/alert.wav"));
  makeEffect(Sfx::Move, QLatin1String("qrc:/sounds/sfx/move.wav"));
  makeEffect(Sfx::Put, QLatin1String("qrc:/sounds/sfx/put.wav"));
  makeEffect(Sfx::GrabDisguise, QLatin1String("qrc:/sounds/sfx/bonus.wav"));
  makeEffect(Sfx::GameOver, QLatin1String("qrc:/sounds/sfx/gameOver.wav"));
  makeEffect(Sfx::Win, QLatin1String("qrc:/sounds/sfx/success.wav"));

  // Pre-carga: un pequeño play/stop para que el buffer quede listo
  preloadAllSfx();
}

// Pre-carga todos los efectos de sonido
void SoundManager::preloadAllSfx()
{
  for (auto *fx : m_sfxMap)
  {
    // Al conectar a statusChanged podemos parar tras Ready, pero
    // con un play-stop rápido suele bastar:
    fx->play();
    fx->stop();
  }
}

// Reproduce un efecto de sonido no bloqueante
void SoundManager::playSfx(Sfx id)
{
  if (m_muted)
    return;

  if (auto it = m_sfxMap.find(id); it != m_sfxMap.end())
  {
    auto *fx = it.value();
    if (fx->status() == QSoundEffect::Ready)
      fx->play();
  }
}

// Reproduce un efecto de sonido bloqueante
void SoundManager::playBlockingSfx(Sfx id)
{
  if (m_muted)
    return;
    
  if (auto it = m_sfxMap.find(id); it != m_sfxMap.end())
  {
    auto *fx = it.value();
    if (fx->status() != QSoundEffect::Ready)
      return;

    fx->play();

    // 1) La música estaba sonando? la pausamos
    bool wasPlaying = m_musicPlayer->state() == QMediaPlayer::PlayingState;
    if (wasPlaying)
      m_musicPlayer->pause();

    // 2) Nos conectamos a playingChanged y desconectamos en cuanto termine
    QMetaObject::Connection conn;
    conn = connect(fx, &QSoundEffect::playingChanged, this,
                   [this, fx, wasPlaying, conn]() mutable
                   {
                     // cuando deje de “isPlaying()” volvemos a la música
                     if (!fx->isPlaying() && wasPlaying)
                     {
                       m_musicPlayer->play();
                       // desconectamos esta lambda para que no se vuelva a disparar
                       disconnect(conn);
                     }
                   });

    // 3) Disparamos el SFX
    fx->play();
  }
}

// Inicializa las listas de reproducción de música
void SoundManager::initPlaylists()
{
  auto makeList = [&](MusicMood m, const QStringList &tracks)
  {
    auto *plist = new QMediaPlaylist(this);
    for (auto &t : tracks)
      plist->addMedia(QUrl(t));
    plist->setPlaybackMode(QMediaPlaylist::Loop);
    m_playlists[m] = plist;
  };

  // Rutas qrc de tus pistas
  makeList(MusicMood::MainMenu, {"qrc:/sounds/music/menu/peaceful.ogg"});
  makeList(MusicMood::Game, {"qrc:/sounds/music/game/ascension.ogg", "qrc:/sounds/music/game/dungeon.ogg", "qrc:/sounds/music/game/ruins.ogg"});
  makeList(MusicMood::Editor, {"qrc:/sounds/music/editor/chill.ogg"});
}

// Reproduce música de fondo según el estado del juego
void SoundManager::playMusic(MusicMood mood)
{
  if (auto it = m_playlists.find(mood); it != m_playlists.end())
  {
    m_musicPlayer->setPlaylist(it.value());
    m_musicPlayer->play();
  }
}

// Detiene la música de fondo
void SoundManager::stopMusic()
{
  m_musicPlayer->stop();
}

// Pausa la música de fondo
void SoundManager::pauseMusic()
{
  if (m_musicPlayer->state() == QMediaPlayer::PlayingState)
    m_musicPlayer->pause();
}

// Reanuda la música de fondo si estaba pausada
void SoundManager::resumeMusic()
{
  if (m_musicPlayer->state() == QMediaPlayer::PausedState)
    m_musicPlayer->play();
}

// Establece el volumen de la música de fondo
void SoundManager::setMusicVolume(qreal v)
{
  m_musicPlayer->setVolume(int(v * 100));
}

// Obtiene el volumen de la música de fondo
qreal SoundManager::musicVolume() const
{
  return m_musicPlayer->volume() / 100.0;
}

// Establece el estado de silencio
void SoundManager::setMuted(bool on)
{
  m_muted = on;
  m_musicPlayer->setMuted(on);
}

// Verifica si el sonido está silenciado
bool SoundManager::isMuted() const
{
  return m_muted;
}

// Alterna el estado de silencio
void SoundManager::toggleMute()
{
  setMuted(!m_muted);
}