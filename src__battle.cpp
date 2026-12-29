// 一定一定要注意存活关系，不要打似人！！！！！！！
#include "battle.h"

#include "unit.h"
#include "army_manager.h"
#include "report.h"
#include "robot.h"
#include "enemy.h"
#include "stages.h"

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
namespace abyss {

// 在这里实现三关的主循环
// 继承抽象类，自己实现
class RealBattle : public BattleContext {  // 战场具体执行什么
  public:
  int allturn = 0;
  void SpawnEnemy  (const std::string& id, const std::string& name,
                          int hp, int atk) override{
                            // 用annou...来登场
                            auto a = std::make_shared<monster>(id,name,hp,atk); // 不能直接unit，因为虚函数
                            a -> Announce();
                            army.add(a);    // 加入敌方单位                 
                           }
  void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override {
                            auto &a =unit;
                            a -> Announce();
                            army.add(a);    // 加入敌方单位                 
                           }
  std::vector<class Unit*> AliveOf(bool hero_side) override {   // 靠我传进去的是ture还是false来计算
      std::vector<Unit*> a;
      for(const auto& b : army.units){  // b为智能指针
      if(b ->Alive() && b-> IsHero() == hero_side ){
        a.push_back(b.get());
      }    
      }
      return a;
  }
  void Petrify(const std::string& unit_id, int turns) override{
    auto a =army.FindUnit(unit_id);
    // 先空着   
    if(a==nullptr) return;
    else{petrified_.push_back(shihua{2,a->Id()});};
  }
  void Petrifynext(){
      if(!petrified_.empty()) 
      {for (auto it = petrified_.begin(); it != petrified_.end();) {
      --it->restturn;
      if (it->restturn <= 0) {
      it = petrified_.erase(it);  //注意it会自己向下跳
      }
      else{it++;}
      }
    }
  }
  void PurePetrify(Unit*p){
    petrified_.erase(
    std::remove_if(petrified_.begin(), petrified_.end(),
        [p](shihua x) { return x.id==p->Id(); }),  //注意捕获
    petrified_.end()
    );

  }
  Unit*FindPetrify(){
        std::vector<Unit*> alive;
        auto a=AliveOf(true);
        if(a.empty()) return nullptr; 
        for (Unit* u : a){
          for (const auto& p : petrified_) 
          {
          if (p.id == u->Id()) return u;
   
          }
        }
        return nullptr;
   }
   bool IsPetrified(const std::string& id) const {
    for (const auto& p : petrified_) {
        if (p.id == id) return true;
    }
    return false;
    }
  void souldamage(std::vector<Unit*> units){
     
        for(const auto &a : units){
          int aaa=a->Unit::TakeDamage(std::min(20,a->Hp()));  //直接调用基类
          Attack("soul", a->Id(),aaa);
      }


    }
    void fairybless(std::vector<Unit*> units, bool isblessed){
      if( isblessed){
         for(const auto &a : units){
          a->Heal(12);
        }
      }
    };
  bool dragonstage2(Unit* k,RealBattle &r){
      if(k->Id()=="dragon"&&k->Hp()<=90){
        k->Heal(k->MaxHp()-k->Hp());
        auto h=std::make_shared<soul>("soul","龙灵",90,28);
        r.SpawnEnemyUnit(h);
        return true;
      }
      else return false;
    }
  

  void Setup(const stage& s) {
    // 初始化战场,s用来造敌人
    auto w = std::make_shared<warrior>("warrior", "卡尔文", 150, 24);  //创建一个，登场一个的形式不符合判题机
    auto sh = std::make_shared<shield>("shield", "布莱恩", 180, 11);
    auto c = std::make_shared<cleric>("cleric", "艾琳", 130, 4);

    w->Announce();
    sh->Announce();
    c->Announce();

    army.add(w);
    army.add(sh);
    army.add(c);

    for (const auto& e : s.penemy) {
      std::shared_ptr<Unit> m;
      switch(e.type){
        case 1:
        m = std::make_shared<monster>(e.id, e.name, e.hp, e.atk);  //解释我的疑惑，用循环来初始化，所以需要stages,让s分别等于std::vector<stage>Build_thre_stage()的1，2，3
        break;
        case 2:
        m = std::make_shared<Abysswitch>(e.id, e.name, e.hp, e.atk); 
        break;
        case 3:
        m = std::make_shared<BoneArmorGuard>(e.id, e.name, e.hp, e.atk); 
        break;
        // 初始化敌人的时候，用自己写的继承类来，在管理类存的时候用units
        case 4:
        m = std::make_shared<Dragon>(e.id, e.name, e.hp, e.atk);
        break;
      }
      m->Announce();
      army.add(m);
    }}
    bool xunhuan() {
      while(true){
        allturn++;
        auto good =  AliveOf(true);                                                 //指针容器，活着
        auto bad = AliveOf(false);                                                  //指针容器，活着
        if (good.empty()) return false;
        if (bad.empty()) return true;   // 用empty来检测
        for (Unit* e : bad) {
                if (e->Id() == "soul") {fairybless(good,true);break;}
              }
        for(const auto &a:good){
          if(!a->Alive()) continue;
          if(IsPetrified(a->Id())==true){
            continue;
          }
          if (a->Id() == "cleric"){
            // 单独开一个
            if(FindPetrify()){
              PurePetrify(FindPetrify());
              continue;
            }

            else {
            Unit* target = army.FindHurtMost(true);
            if (target != nullptr) {
              int real_heal = std::min(target->MaxHp() - target->Hp(), 15);
              if (real_heal > 0) {
              target->Heal(real_heal);
                  }
            }
          }
          }
          else{
          auto targets=AliveOf(false);
          if (targets.empty()) break;   // 补丁：打第一个，不是打最弱的
          Unit* weakest = targets.front();
          int actual = weakest -> TakeDamage(a->Power());
          // 构造的时候就决定了是monster
          Attack(a->Id(), weakest->Id(), actual);
          if(!weakest->Alive()){
            Die(weakest->Id());
          }
        }
      }  

// 敌方

       
      for(const auto &b : bad){
        if (!b->Alive()) continue;
         // 在类里面调用的话，就用*this
        else{
          if(b->Id()=="dragon"&&std::find_if(bad.begin(),bad.end(),[](Unit* &u){return u->Id()=="soul";})==bad.end()){
            if(dragonstage2(b,*this))
            {
                       
              
            }
            
          }
          if(b->Id()=="mage"){
            if(allturn%3==0 && this->AliveOf(false).size() < 5){   //判断大小是不是对的
              b->OnTurn(*this);
            }
            auto healtarget=army.Findweakest(true);
            if(healtarget!=nullptr){
               healtarget->Heal(14);
            }
            
          }
         else{b->OnTurn(*this); }
        
        auto heroes = AliveOf(true); 
        if(heroes.empty()) return false;
        auto it = std::find_if(
        heroes.begin(),
        heroes.end(),
        [](Unit* &u) {
        return u->Id() == "shield";
          }
        );
        Unit* target = nullptr;
        if (it != heroes.end()) {   
        target = *it;
        }
        else{
          target = heroes.front();
        }
        if(( b->Id()=="dragon"&&army.FindSoul()==true))
        {

        }
        else if(b->Id()=="soul"){
          souldamage(heroes);
          for(const auto  &n : heroes){
            if(!n->Alive()){
              Die(n->Id());
            }
          }
        }
        else{int actual = target -> TakeDamage(b->Power());
        Attack(b->Id(), target->Id(), actual); }       
        if(!target->Alive()){
            Die(target->Id());
        
        }
        
        
      }
      
      }      
      Petrifynext();
    } 
  }  
 
  private:
    manager army; // 设出管理类，注意为private
    typedef struct shihua{
      int restturn;
      std::string id;
    }shihua;   // 解决石化回合数要求
    std::vector<shihua> petrified_;
    
};
 // 不要放在类里面
void RunAllStages(){
    auto stage = Build_thre_stage();
    for(int i=0;i<3;i++){
       StageMark(i+1, stage[i].name);
       RealBattle battle; 
      battle.Setup(stage[i]);
       if (!battle.xunhuan()) {
      std::cout << "LOSE\n";
      return;
    }
  }
  std::cout << "WIN\n";
  }



}  // namespace abyss