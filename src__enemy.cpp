#include "enemy.h"

namespace abyss {

// 在这里实现所有敌人类型
class monster:public Unit{
    monster(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override{
        return false;
    };
    virtual int Power() const{return atk_;} ;
    virtual void OnTurn(BattleContext& ctx){(void)ctx;}; 
    virtual int TakeDamage(int damage){const int actual = std::min(damage, hp_);
    hp_ -= actual;
    return actual;
  };
};





}  // namespace abyss
