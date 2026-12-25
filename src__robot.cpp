#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位
class warrior :public Unit{
    public:
        warrior(std::string id, std::string name, int hp, int atk):Unit(std::move(id),std::move(name),hp,atk){};
         bool IsHero() const override{return true;};
         int Power() const override{return atk_;};
         void OnTurn(BattleContext& ctx) override{ (void)ctx; } ;
         int TakeDamage(int damage) override{
            int damage1=damage-2;
            const int actual = std::min(damage1, hp_);
            hp_ -= actual;
            return actual;
         };
};
class shield :public Unit{
    public:
        shield(std::string id, std::string name, int hp, int atk);
         bool IsHero() const override{return true;};
         int Power() const override{return atk_;};
         void OnTurn(BattleContext& ctx) override{ (void)ctx; } ;
         int TakeDamage(int damage) override{
            int damage1=damage-4;
            const int actual = std::min(damage1, hp_);
            hp_ -= actual;
            return actual;
         };
};
class cleric :public Unit{
    public:
        cleric(std::string id, std::string name, int hp, int atk);
         bool IsHero() const override{return true;};
         int Power() const override{return atk_;};
         void OnTurn(BattleContext& ctx) override{ (void)ctx; } ;
         int TakeDamage(int damage) override{
            const int actual = std::min(damage, hp_);
            hp_ -= actual;
            return actual;
         };
};







}  // namespace abyss
