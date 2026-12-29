#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位

   
        warrior::warrior(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
        bool warrior:: IsHero() const {return true;};
        int warrior::Power() const {return atk_;};
        void warrior::OnTurn(BattleContext& ctx) { (void)ctx; } ;
        int warrior::TakeDamage(int damage) {
            int damage1=std::max(0,damage-2);
            const int actual = std::min(damage1, hp_);
            hp_ -= actual;
            return actual;
         };


        shield::shield(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
         bool shield:: IsHero() const {return true;};
         int shield::Power() const {return atk_;};
         void shield::OnTurn(BattleContext& ctx){ (void)ctx; } ;
         int shield::TakeDamage(int damage) {         
            int damage1=std::max(0,damage-4);
            const int actual = std::min(damage1, hp_);
            hp_ -= actual;
            return actual;
         };


    
        cleric::cleric(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
         bool cleric::IsHero() const {return true;};
         int cleric::Power() const {return atk_;};
         void cleric::OnTurn(BattleContext& ctx) { (void)ctx; } ;
         int cleric::TakeDamage(int damage){  //奶妈就不打人了，进行治疗
            const int actual = std::min(damage, hp_);
           hp_ -= actual;
            return actual;
         


};

}





 // namespace abyss
