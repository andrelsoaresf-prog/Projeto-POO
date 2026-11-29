#ifndef RPG_CONTRATO_HPP
#define RPG_CONTRATO_HPP

#include "rpg/AtaqueCritico.hpp"
#include "rpg/Combate.hpp"
#include "rpg/Guerreiro.hpp"
#include "rpg/Inimigo.hpp"
#include "rpg/Mago.hpp"
#include "rpg/Personagem.hpp"
#include <type_traits>
#include <memory> 
#include <vector>

// a) Base abstrata
static_assert(std::is_abstract_v<Personagem>,
              "Personagem deve ser uma classe abstrata.");

// b) Destrutor virtual na base
static_assert(std::has_virtual_destructor_v<Personagem>,
              "Personagem deve possuir destrutor virtual.");

// c) Base nao copiavel (evita object slicing)
static_assert(!std::is_copy_constructible_v<Personagem>,
              "Personagem nao pode ter construtor de copia.");
static_assert(!std::is_copy_assignable_v<Personagem>,
              "Personagem nao pode ter atribuicao por copia.");

// d) Interface sem dados (apenas o ponteiro oculto da vtable)
static_assert(std::is_abstract_v<AtaqueCritico>,
              "AtaqueCritico deve ser uma interface abstrata.");
static_assert(sizeof(AtaqueCritico) == sizeof(void*),
              "AtaqueCritico nao pode armazenar atributos de dados.");

// e) Subclasses concretas e marcadas como final
static_assert(!std::is_abstract_v<Mago> && std::is_final_v<Mago>,
              "Mago deve ser concreta e final.");
static_assert(!std::is_abstract_v<Guerreiro> && std::is_final_v<Guerreiro>,
              "Guerreiro deve ser concreta e final.");
static_assert(!std::is_abstract_v<Inimigo> && std::is_final_v<Inimigo>,
              "Inimigo deve ser concreta e final.");

// f) Relacao de heranca publica ("e um" Personagem)
static_assert(std::is_base_of_v<Personagem, Mago>,
              "Mago deve derivar de Personagem.");
static_assert(std::is_base_of_v<Personagem, Guerreiro>,
              "Guerreiro deve derivar de Personagem.");
static_assert(std::is_base_of_v<Personagem, Inimigo>,
              "Inimigo deve derivar de Personagem.");

static_assert(std::is_base_of_v<AtaqueCritico, Guerreiro>,
              "Guerreiro deve implementar a interface AtaqueCritico.");

// h) Heranca privada na colecao (e base, mas NAO e conversivel publicamente)
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<Personagem>>, Combate>,
              "Combate deve herdar de std::vector<std::unique_ptr<Personagem>>.");
static_assert(!std::is_convertible_v<Combate*, std::vector<std::unique_ptr<Personagem>>*>,
              "Combate deve usar heranca privada para ocultar a conversao para std::vector.");


#endif