// SoundManager.cpp
#include "SoundManager.h"

#include <QCoreApplication>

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

    // 1) ¿La música estaba sonando? la pausamos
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

void SoundManager::playMusic(MusicMood mood)
{
  if (auto it = m_playlists.find(mood); it != m_playlists.end())
  {
    m_musicPlayer->setPlaylist(it.value());
    m_musicPlayer->play();
  }
}

void SoundManager::stopMusic()
{
  m_musicPlayer->stop();
}

void SoundManager::pauseMusic()
{
  if (m_musicPlayer->state() == QMediaPlayer::PlayingState)
    m_musicPlayer->pause();
}

void SoundManager::resumeMusic()
{
  if (m_musicPlayer->state() == QMediaPlayer::PausedState)
    m_musicPlayer->play();
}

void SoundManager::setMusicVolume(qreal v)
{
  m_musicPlayer->setVolume(int(v * 100));
}

qreal SoundManager::musicVolume() const
{
  return m_musicPlayer->volume() / 100.0;
}

void SoundManager::setMuted(bool on)
{
  m_muted = on;
  m_musicPlayer->setMuted(on);
}

bool SoundManager::isMuted() const
{
  return m_muted;
}

void SoundManager::toggleMute()
{
  setMuted(!m_muted);
}