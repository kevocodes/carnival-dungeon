#ifndef DISGUISEUTILS_H
#define DISGUISEUTILS_H

#include <QString>

// Enumeración de disfraces
enum class Disguise
{
  None,
  Knight,
  Skull,
  Troll,
  Viking,
  Wizard
};

// Convierte un Disguise en la clave que usamos en AssetManager
inline QString disguiseKey(Disguise d) {
  switch (d) {
    case Disguise::None:    return "main_character";
    case Disguise::Knight:  return "knight";
    case Disguise::Skull:   return "skull";
    case Disguise::Troll:   return "troll";
    case Disguise::Viking:  return "viking";
    case Disguise::Wizard:  return "wizard";
  }
  return "main_character";
}

// Función auxiliar para mostrar Disguise en texto
static QString disguiseToString(Disguise d)
{
  switch (d)
  {
  case Disguise::None:
    return "None";
  case Disguise::Knight:
    return "Knight";
  case Disguise::Skull:
    return "Skull";
  case Disguise::Troll:
    return "Troll";
  case Disguise::Viking:
    return "Viking";
  case Disguise::Wizard:
    return "Wizard";
  }
  return "";
}

#endif // DISGUISEUTILS_H
