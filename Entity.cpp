#include "Entity.h"
#include "Character.h"   // Hero 定义在此

// ==================== Entity 基类 ====================

Entity::Entity(const std::string& name, int hp)
    : m_name(name), m_hp(hp), m_maxHp(hp) {
}

void Entity::takeDamage(int dmg) {
    m_hp -= dmg;
    if (m_hp < 0) m_hp = 0;
}

void Entity::heal(int amount) {
    m_hp += amount;
    if (m_hp > m_maxHp) m_hp = m_maxHp;
}


// ==================== Item 基类 ====================

Item::Item(const std::string& name, const std::string& desc)
    : Entity(name, 0), m_description(desc) {
}

void Item::display() const {
    std::cout << "[道具] " << m_name << " - " << m_description << std::endl;
}


// ==================== Potion 治疗药水 ====================

Potion::Potion()
    : Item("治疗药水", "恢复30点生命值") {
}

void Potion::use(Hero& hero) {
    hero.heal(30);
    std::cout << "  >>> 使用治疗药水，恢复30点HP！<<<" << std::endl;
}


// ==================== Grenade 手榴弹 ====================

Grenade::Grenade()
    : Item("手榴弹", "对敌人造成40点伤害"), m_damage(40) {
}

void Grenade::use(Hero& hero) {
    // 实际伤害在 Game 中结算（需要知道当前敌人）
    std::cout << "  >>> 投掷手榴弹，造成" << m_damage << "点伤害！<<<" << std::endl;
}
