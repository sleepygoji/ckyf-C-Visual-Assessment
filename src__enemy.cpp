#include "enemy.h"

namespace abyss {

// 在这里实现所有敌人类型
    //小兵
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



  //内鬼法师
     Abysswitch::Abysswitch(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
    bool Abysswitch::IsHero() const{
      return false;
    }
    int Abysswitch::Power() const{return atk_;} ;
    void Abysswitch::OnTurn(BattleContext& ctx){
      
      ctx.SpawnEnemy("skel1","骷髅战士",35,11);
    }
    int Abysswitch::TakeDamage(int damage){const int actual = std::min(damage, hp_);
    hp_ -= actual;
    return actual;
    };





// 减伤战士
    BoneArmorGuard::BoneArmorGuard(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
    bool BoneArmorGuard::IsHero() const{
      return false;
    }
    int BoneArmorGuard::Power() const{return atk_;} ;
    void BoneArmorGuard::OnTurn(BattleContext& ctx){(void)ctx;}
    int BoneArmorGuard::TakeDamage(int damage){
    int damage1=damage*7/10;
    const int actual = std::min(damage1, hp_);
    hp_ -= actual;
    return actual;}


//巨龙
      Dragon::Dragon(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
      bool Dragon::IsHero() const{
      return false;
    }
      int Dragon::Power() const{return atk_;} ;
      int Dragon::TakeDamage(int damage){
        int actual = damage;
        int pattern=turn/4;
        switch(pattern%3){
          case0:
          int damage1=damage*5/10;
          actual = std::min(damage1, hp_);
          hp_ -= actual;
          return actual;
          
          case1:
          actual = std::min(damage, hp_);
           hp_ -= actual;
          return actual;
          
          case2:
          int damage3=damage/10;
          actual = std::min(damage3, hp_);
          hp_ -= actual;
          return actual;
               
        }




      }
      void Dragon::add_turn(){
           turn++;
      };
      void Dragon::OnTurn(BattleContext& ctx){
        

      }














  };



   




 // namespace abyss
