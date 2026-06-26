#pragma once
#include "Entity.h"
#include <vector>
#include <memory>

class Game;

/**
 * @brief 角色基类 - 继承自 Entity
 *
 * 所有可战斗角色的抽象基类，新增攻击力、防御力属性
 * 以及纯虚函数 takeAction() 定义每回合行动逻辑。
 */
class Character : public Entity {
protected:
    int m_atk;   // 攻击力
    int m_def;   // 防御力

public:
    Character(const std::string& name, int hp, int atk, int def);
    virtual ~Character() = default;

    void display() const override;

    // 纯虚函数：决定本回合行动（玩家=输入，怪物=AI）
    virtual int takeAction(Game& game) = 0;

    // 战斗接口
    virtual int  attack() const;                     // 计算普通攻击伤害
    virtual int  defend();                           // 防御姿态
    virtual void onDefeated() const;

    // 访问器
    int getAtk() const { return m_atk; }
    int getDef() const { return m_def; }
    void buffAtk(int amount) { m_atk += amount; }
    void buffDef(int amount) { m_def += amount; }
    void setDefBuff(bool v) { m_defBuff = v; }

protected:
    bool m_defBuff;   // 本回合是否处于防御状态
};


// ============================================================
// Hero - 英雄类（玩家操控）
// ============================================================

class Hero : public Character {
private:
    int m_mp;           // 法力值
    int m_maxMp;        // 最大法力值
    std::vector<std::unique_ptr<Item>> m_inventory;  // 道具背包

public:
    Hero(const std::string& name = "勇者");

    void display() const override;
    int  takeAction(Game& game) override;

    // 英雄技能
    int powerStrike();   // 强力打击：消耗5MP，2倍攻击
    int healSpell();     // 治愈术：消耗8MP，恢复25HP

    // 道具管理（多态：基类指针存储派生类对象）
    void addItem(std::unique_ptr<Item> item);
    void useItem(int index, Game& game);
    int  getItemCount() const { return (int)m_inventory.size(); }
    const std::vector<std::unique_ptr<Item>>& getInventory() const {
        return m_inventory;
    }

    // MP管理
    int  getMp()    const { return m_mp; }
    int  getMaxMp() const { return m_maxMp; }
    void spendMp(int amount) { m_mp -= amount; }
    void restoreMp(int amount);

    void onDefeated() const override;
};


// ============================================================
// Monster - 怪物抽象基类
//   所有怪物的公共基类，提供经验奖励和AI接口
// ============================================================

class Monster : public Character {
protected:
    int m_expReward;   // 击败后获得的经验值

public:
    Monster(const std::string& name, int hp, int atk, int def, int exp);
    virtual ~Monster() = default;

    void display() const override;
    virtual int  takeAction(Game& game) override = 0;  // 派生类各自实现AI
    int  getExpReward() const { return m_expReward; }
    void onDefeated() const override;
};


// ============================================================
// Slime - 史莱姆（最弱怪物）
//   AI：随机攻击或逃跑
// ============================================================

class Slime : public Monster {
public:
    Slime();
    void display() const override;
    int  takeAction(Game& game) override;
};


// ============================================================
// Goblin - 哥布林（中等怪物）
//   AI：偏好攻击，偶尔防御
// ============================================================

class Goblin : public Monster {
public:
    Goblin();
    void display() const override;
    int  takeAction(Game& game) override;
};


// ============================================================
// Dragon - 巨龙（Boss级怪物）
//   AI：高概率使用特殊技能，攻击+吐息循环
// ============================================================

class Dragon : public Monster {
private:
    bool m_enraged;   // 半血后进入激怒状态

public:
    Dragon();
    void display() const override;
    int  takeAction(Game& game) override;
    int  fireBreath();  // 龙息：无视防御的强力攻击
    bool isEnraged() const { return m_enraged; }
};
