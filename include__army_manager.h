// 军队管理类：所有单位的增删查改

#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {
class manager{  //这就是要求的管理类，用几个函数实现增删查改，用指针容器存单位

private:    // 不直接改，学习关1，用函数改
std::vector<std::shared_ptr<Unit>> units;
public:
    void add(std::shared_ptr<Unit> unit);  //zeng
    void adelete(std::shared_ptr<Unit> unit);  //shan
    Unit* FindUnit(std::shared_ptr<Unit> unit); //cha




};














// 在这里声明你的管理类

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
