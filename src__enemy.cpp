#include "enemy.h"

namespace abyss {

// 在这里实现所有敌人类型

    monster::monster(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
     bool monster::IsHero() const {
        return false;
    };
    int monster::Power() const{return atk_;} ;
    void monster::OnTurn(BattleContext& ctx){(void)ctx;}; 
     int monster::TakeDamage(int damage){const int actual = std::min(damage, hp_);
    hp_ -= actual;
    return actual;
  };
  
};





 // namespace abyss
