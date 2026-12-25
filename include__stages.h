// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

// 在这里声明构造三关的函数
struct enemy_data{
    std::string id;
    std::string name;
    int hp; 
    int atk;
} ;

std::vector<std::shared_ptr<enemy_data>> enemy_data1;




}  // namespace abyss

#endif  // STAGES_H_
