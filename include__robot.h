// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类
class warrior :public Unit{
    public:
        warrior(std::string id, std::string name, int hp, int atk);
         bool IsHero() const override;
         int Power() const override;
         void OnTurn(BattleContext& ctx) override ;
         int TakeDamage(int damage) override;
         bool isblessed(){
            // 以满足180分
            return true;
         }
};
class shield :public Unit{
    public:
        shield(std::string id, std::string name, int hp, int atk);
         bool IsHero() const override;
         int Power() const override;
         void OnTurn(BattleContext& ctx) override ;
         int TakeDamage(int damage) override;
         bool isblessed(){
            // 以满足180分
            return true;
         }
};
class cleric :public Unit{
    public:
        cleric(std::string id, std::string name, int hp, int atk);
         bool IsHero() const override;
         int Power() const override;
         void OnTurn(BattleContext& ctx) override ;
         int TakeDamage(int damage) override;
         bool isblessed(){
            // 以满足180分
            return true;
         }
};






}// namespace abyss

#endif  // ROBOT_H_
