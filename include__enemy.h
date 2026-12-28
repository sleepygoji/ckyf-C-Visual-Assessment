// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"
// 用智能指针是在战场函数里让敌人登场的，在声明与定义里就找每一类的1个就行
namespace abyss {
// 在这里声明你的敌人类型
class monster:public Unit{
    public:
    monster(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override;
    virtual int Power() const override;
    virtual void OnTurn(BattleContext& ctx); 
    virtual int TakeDamage(int damage);
    
};
class Abysswitch:public Unit{
    public:
    Abysswitch(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override;
    virtual int Power() const ;
    virtual void OnTurn(BattleContext& ctx); 
    virtual int TakeDamage(int damage);

};
class BoneArmorGuard:public Unit{

    public:
    BoneArmorGuard(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override;
    virtual int Power() const ;
    virtual void OnTurn(BattleContext& ctx); 
    virtual int TakeDamage(int damage);

};
class Dragon:public Unit{
    public:
    Dragon(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override;
    virtual int Power() const ;
    virtual void OnTurn(BattleContext& ctx); 
    virtual int TakeDamage(int damage)override;
    void add_turn();
    Unit*FindHpMost();
    private:int turn=0;// 要求在takedamage重载，且传参类型不可变
};
class soul:public Unit{
    public:
    soul(std::string id, std::string name, int hp, int atk);
    virtual bool IsHero() const override;
    virtual int Power() const ;
    virtual void OnTurn(BattleContext& ctx); 
    void souldamage(std::vector<Unit*> units){
        for(const auto &a : units){
            


        }
    }


};





}  // namespace abyss

#endif  // ENEMY_H_
