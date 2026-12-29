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
    int type;
} ;
struct stage{
    std::string name;
    std::vector<enemy_data> penemy;
};
//构造三关函数
std::vector<stage>Build_thre_stage();

}  // namespace abyss

#endif  // STAGES_H_
