#include "Character.h"
#include "Game.h"
#include <iostream>
#include <random>
#include <ctime>

static std::mt19937 s_rng(static_cast<unsigned>(std::time(nullptr)));

// ==================== Character 基类 ====================

Character::Character(const std::string& name, int hp, int atk, int def)
    : Entity(name, hp), m_atk(atk), m_def(def), m_defBuff(false) {
}

void Character::display() const {
    std::cout << "[" << m_name << "] HP:" << m_hp << "/" << m_maxHp
              << " ATK:" << m_atk << " DEF:" << m_def;
    if (m_defBuff) std::cout << " [防御]";
}

int Character::attack() const {
    return m_atk;
}

int Character::defend() {
    m_defBuff = true;
    return 0;
}

void Character::onDefeated() const {
    std::cout << "\n  --- " << m_name << " 被击败！---" << std::endl;
}


// ==================== Hero 英雄类 ====================

Hero::Hero(const std::string& name)
    : Character(name, 120, 18, 8), m_mp(30), m_maxMp(30) {

    // 初始道具：2个治疗药水 + 1个手榴弹
    m_inventory.push_back(std::make_unique<Potion>());
    m_inventory.push_back(std::make_unique<Potion>());
    m_inventory.push_back(std::make_unique<Grenade>());
}

void Hero::display() const {
    std::cout << "[勇者] HP:" << m_hp << "/" << m_maxHp
              << " MP:" << m_mp << "/" << m_maxMp
              << " ATK:" << m_atk << " DEF:" << m_def;
    if (m_defBuff) std::cout << " [防御]";
    std::cout << "  道具:" << m_inventory.size() << "个";
}

int Hero::takeAction(Game& game) {
    // 玩家输入由 Game::handleBattle() 处理，此处由外部调用具体方法
    return 0;
}

int Hero::powerStrike() {
    if (m_mp < 5) return -1;
    m_mp -= 5;
    std::cout << "  >>> 强力打击！ <<<" << std::endl;
    return m_atk * 2;
}

int Hero::healSpell() {
    if (m_mp < 8) return -1;
    m_mp -= 8;
    int amount = 25;
    heal(amount);
    std::cout << "  >>> 治愈术！恢复" << amount << "点HP <<<" << std::endl;
    return 0;
}

void Hero::restoreMp(int amount) {
    m_mp += amount;
    if (m_mp > m_maxMp) m_mp = m_maxMp;
}

void Hero::addItem(std::unique_ptr<Item> item) {
    m_inventory.push_back(std::move(item));
}

void Hero::useItem(int index, Game& game) {
    if (index < 0 || index >= (int)m_inventory.size()) return;
    m_inventory[index]->use(*this);   // 多态调用
    m_inventory.erase(m_inventory.begin() + index);
}

void Hero::onDefeated() const {
    std::cout << "\n  *** 勇者倒下了...游戏结束 ***" << std::endl;
}


// ==================== Monster 怪物基类 ====================

Monster::Monster(const std::string& name, int hp, int atk, int def, int exp)
    : Character(name, hp, atk, def), m_expReward(exp) {
}

void Monster::display() const {
    std::cout << "[" << m_name << "] HP:" << m_hp << "/" << m_maxHp
              << " ATK:" << m_atk << " DEF:" << m_def
              << " EXP:" << m_expReward;
}

void Monster::onDefeated() const {
    std::cout << "\n  === " << m_name << " 被打倒！获得 " << m_expReward
              << " 点经验！===" << std::endl;
}


// ==================== Slime 史莱姆 ====================

Slime::Slime()
    : Monster("史莱姆", 40, 10, 3, 30) {
}

void Slime::display() const {
    std::cout << "[史莱姆] 黏糊糊的弱小魔物  HP:" << m_hp << "/" << m_maxHp;
}

int Slime::takeAction(Game& game) {
    // 50%攻击，30%发呆，20%试图逃跑
    std::uniform_int_distribution<int> dist(1, 100);
    int roll = dist(s_rng);

    if (roll <= 50) {
        std::cout << "  史莱姆跳起来撞击！" << std::endl;
        return attack();
    } else if (roll <= 80) {
        std::cout << "  史莱姆呆呆地望着你..." << std::endl;
        return 0;
    } else {
        std::cout << "  史莱姆试图逃跑但失败了！" << std::endl;
        return 0;
    }
}


// ==================== Goblin 哥布林 ====================

Goblin::Goblin()
    : Monster("哥布林", 60, 16, 6, 60) {
}

void Goblin::display() const {
    std::cout << "[哥布林] 狡猾的绿皮怪物  HP:" << m_hp << "/" << m_maxHp;
}

int Goblin::takeAction(Game& game) {
    std::uniform_int_distribution<int> dist(1, 100);
    int roll = dist(s_rng);

    if (roll <= 65) {
        std::cout << "  哥布林挥舞匕首刺来！" << std::endl;
        return attack();
    } else if (roll <= 85) {
        std::cout << "  哥布林进入防御姿态！" << std::endl;
        return defend();
    } else {
        // 暴击：1.5倍伤害
        std::cout << "  哥布林发动偷袭（暴击）！" << std::endl;
        return (int)(m_atk * 1.5);
    }
}


// ==================== Dragon 巨龙 ====================

Dragon::Dragon()
    : Monster("巨龙", 120, 25, 12, 150), m_enraged(false) {
}

void Dragon::display() const {
    std::cout << "[巨龙] 远古的火焰霸主  HP:" << m_hp << "/" << m_maxHp;
    if (m_enraged) std::cout << " [激怒!]";
}

int Dragon::takeAction(Game& game) {
    // 半血以下进入激怒状态
    if (m_hp <= m_maxHp / 2 && !m_enraged) {
        m_enraged = true;
        m_atk += 8;
        std::cout << "\n  *** 巨龙陷入激怒！攻击力大幅提升！***" << std::endl;
    }

    std::uniform_int_distribution<int> dist(1, 100);
    int roll = dist(s_rng);

    if (m_enraged && roll <= 40) {
        return fireBreath();
    } else if (roll <= 70) {
        std::cout << "  巨龙挥动巨爪！" << std::endl;
        return attack();
    } else if (roll <= 85) {
        return fireBreath();
    } else {
        std::cout << "  巨龙咆哮威慑，降低了你的防御！" << std::endl;
        return attack();
    }
}

int Dragon::fireBreath() {
    std::cout << "  >>> 巨龙喷出烈焰吐息！无视防御！<<<" << std::endl;
    return m_atk + 15;  // 龙息造成额外伤害
}
