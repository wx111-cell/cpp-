#pragma once
#include "Character.h"
#include <memory>
#include <string>

/**
 * @brief 游戏战斗控制器
 *
 * 管理整个RPG战斗流程：3波怪物、回合制战斗、玩家输入处理、
 * 伤害结算、道具使用、胜负判定。持有英雄和当前怪物的指针，
 * 体现了组合关系（Game 包含 Hero 和 Monster）。
 */
class Game {
public:
    enum class State {
        Running,
        Victory,
        Defeat,
        Quit
    };

    enum class Action {
        Attack = 1,    // 普通攻击
        Skill  = 2,    // 使用技能
        Defend = 3,    // 防御
        Item   = 4     // 使用道具
    };

private:
    std::unique_ptr<Hero>    m_hero;          // 英雄（组合关系）
    std::unique_ptr<Monster> m_monster;       // 当前怪物（多态指针）
    State  m_state;
    int    m_wave;            // 当前第几波（1~3）
    int    m_totalExp;        // 累积经验值
    std::string m_message;    // 底部消息

public:
    Game();
    ~Game();

    // 主循环
    void run();

    // ---- 供角色调用的接口 ----
    Hero&    getHero()    { return *m_hero; }
    Monster* getMonster() { return m_monster.get(); }
    int      getWave()    const { return m_wave; }

private:
    // ---- 游戏流程 ----
    void showTitle();
    void startWave(int wave);
    void handleBattle();
    void handlePlayerAction();
    void handleMonsterAction();
    void checkBattleResult();
    void showGameOver();

    // ---- 战斗结算 ----
    void applyDamage(Character& target, int rawDamage);
    int  calcDefense(const Character& target, int rawDamage) const;

    // ---- 辅助 ----
    void render() const;
    void clearScreen() const;
    void setColor(int color) const;
    void resetColor() const;
    void waitKey(const std::string& msg = "按任意键继续...") const;
};
