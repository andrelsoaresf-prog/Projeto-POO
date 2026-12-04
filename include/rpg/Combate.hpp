#ifndef RPG_COMBATE_HPP
#define RPG_COMBATE_HPP

#include "rpg/Personagem.hpp"
#include "rpg/RegistroDeArena.hpp"
#include <memory>

using Combate = RegistroDeArena<std::unique_ptr<Personagem>>;

#endif