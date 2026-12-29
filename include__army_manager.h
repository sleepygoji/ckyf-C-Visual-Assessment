// 军队管理类：所有单位的增删查改

#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

class manager{  //这就是要求的管理类，用几个函数实现增删查改，用指针容器存单位
friend class RealBattle;
private:    // 不直接改，学习关1，用函数改
std::vector<std::shared_ptr<Unit>> units; //C++ 允许把“指向派生类的指针或引用”隐式转换成“指向基类的指针或引用”，这正是多态的基础
public:
    void add(std::shared_ptr<Unit> unit);  //zeng
    void adelete(std::shared_ptr<Unit> unit);  //shan
    Unit* FindUnit(const std::string& unit_id); //cha
    void RemoveDead();
    Unit*Findweakest(bool hero_side);
    Unit*FindHurtMost(bool hero_side);
    bool FindSoul();
};



// 在这里声明你的管理类

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
