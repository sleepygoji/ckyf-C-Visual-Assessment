#include "army_manager.h"

namespace abyss {

// 在这里实现管理类

    void manager::add(std::shared_ptr<Unit> unit){
        units.push_back(std::move(unit));
}
    void manager::adelete(std::shared_ptr<Unit> unit){
        units.erase(std::remove(units.begin(), units.end(), unit));
    }
    Unit*  manager::FindUnit(const std::string& unit_id){   //大多数均按id查找，不传指针了
        for(const auto &unit1 : units){
            if(unit1->Id() == unit_id){
                return unit1.get();  // 注意返回值
            }
        }
        return nullptr;
    }
    void manager::RemoveDead(){
        units.erase(
      std::remove_if(units.begin(), units.end(),
                     [](const std::shared_ptr<Unit>& u) { return !u->Alive(); }),
      units.end());
} 
    Unit*manager::Findweakest(bool hero_side){
            
        std::vector<Unit*> alive;
        for (const auto& u : units) {
          if (u->Alive() && u->IsHero() == hero_side && u->Hp()!=u->MaxHp()) {
            alive.push_back(u.get());
          }
        }
        if (alive.empty()) return nullptr;
        // 第二步：在活着的里面找血量最小的那个
        const auto it = std::min_element(
            alive.begin(), alive.end(),
            [](const Unit* a, const Unit* b) { return a->Hp() < b->Hp(); });  // 就是按照函数规定写表达式
        return *it;
      }         
    Unit*manager::FindHurtMost(bool hero_side){
        std::vector<Unit*> alive;
        for (const auto& u : units) {
          if (u->Alive() && u->IsHero() == hero_side && u->Id() != "cleric") {
            alive.push_back(u.get());
          }
        }
        if (alive.empty()) return nullptr;
        else{const auto it = std::max_element(
            alive.begin(), alive.end(),
            [](const Unit* a, const Unit* b) { return a->MaxHp() - a->Hp() < b->MaxHp() - b->Hp(); });
            return *it;}
    }
    bool manager::FindSoul(){
        for (const auto& u : units){
            if(u->Id()=="soul")
            return true;
        }
        return false;
    }

    




}  // namespace abyss
