#pragma once
#include <string>
#include <iostream>

// 前向声明
class Hero;

/**
 * @brief 实体基类 - 所有游戏对象的抽象根类
 *
 * 定义了所有实体的公共接口，包含一个纯虚函数 display()
 * 用于多态显示，以及一个虚函数 getSymbol() 用于界面绘制。
 */
class Entity {
protected:
    std::string m_name;    // 实体名称
    int m_hp;              // 生命值
    int m_maxHp;           // 最大生命值

public:
    Entity(const std::string& name, int hp);
    virtual ~Entity() = default;

    // ---- 纯虚函数：派生类必须实现 ----
    virtual void display() const = 0;

    // ---- 虚函数：派生类可重写 ----
    virtual char getSymbol() const { return '?'; }

    // ---- 公共访问器 ----
    bool isAlive() const { return m_hp > 0; }
    int  getHp()    const { return m_hp; }
    int  getMaxHp() const { return m_maxHp; }
    const std::string& getName() const { return m_name; }

    void takeDamage(int dmg);
    void heal(int amount);
};


/**
 * @brief 道具抽象基类 - 继承自 Entity
 *
 * 定义了道具的统一接口 use(Hero&)，不同道具重写此方法
 * 实现各自的增益/伤害效果。体现了策略模式与多态的结合。
 */
class Item : public Entity {
protected:
    std::string m_description;

public:
    Item(const std::string& name, const std::string& desc);
    virtual ~Item() = default;

    void display() const override;

    // 纯虚函数：对英雄使用道具
    virtual void use(Hero& hero) = 0;

    const std::string& getDesc() const { return m_description; }
};


/**
 * @brief 治疗药水 - 恢复英雄生命值
 */
class Potion : public Item {
public:
    Potion();
    void use(Hero& hero) override;
};


/**
 * @brief 手榴弹 - 对敌人造成大量伤害
 */
class Grenade : public Item {
private:
    int m_damage;

public:
    Grenade();
    void use(Hero& hero) override;
    int getDamage() const { return m_damage; }
};
