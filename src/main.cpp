#include <iostream>
#include <memory>
#include "rpg/Guerreiro.hpp"
#include "rpg/Inimigo.hpp"
#include "rpg/Mago.hpp"
using namespace std;

int main(){
    auto m1 = make_unique<Mago>(100, 200, "Merlim", 50);
    auto g1 = make_unique<Guerreiro>(200, 50, "Arthur", 75);
    auto i1 = make_unique<Inimigo>(500, 150, "Dragão", 80);

    
    return 0;
}