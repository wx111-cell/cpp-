#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <chrono>
#include <cstdlib>

// ==================== 构造与析构 ====================

Game::Game()
    : m_hero(std::make_unique<Hero>("勇者"))
    , m_monster(nullptr)
    , m_state(State::Running)
    , m_wave(0)
    , m_totalExp(0)
    , m_message("") {
}

Game::~Game() = default;


// ==================== 主循环 ====================

void Game::run() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleTitleW(L"RPG Battle - C++ OOP Project");

    showTitle();
    waitKey();

    // 第一波：史莱姆
    startWave(1);
    if (m_state == State::Quit || m_state == State::Defeat) {
        showGameOver();
        return;
    }

    // 波间过渡：恢复并升级
    clearScreen();
    setColor(14);
    std::cout << "\n  ====== 波间休息 ======" << std::endl;
    resetColor();
    std::cout << "  击败史莱姆！获得30经验" << std::endl;
    m_hero->heal(20);
    m_hero->restoreMp(15);
    std::cout << "  恢复了20HP和15MP" << std::endl;
    std::cout << "\n  获得道具：治疗药水 x1" << std::endl;
    m_hero->addItem(std::make_unique<Potion>());
    waitKey();

    // 第二波：哥布林
    startWave(2);
    if (m_state == State::Quit || m_state == State::Defeat) {
        showGameOver();
        return;
    }

    // 波间过渡
    clearScreen();
    setColor(14);
    std::cout << "\n  ====== 波间休息 ======" << std::endl;
    resetColor();
    std::cout << "  击败哥布林！获得60经验" << std::endl;
    m_hero->heal(35);
    m_hero->restoreMp(20);
    std::cout << "  恢复了35HP和20MP" << std::endl;
    std::cout << "\n  攻击力永久+3！" << std::endl;
    m_hero->buffAtk(3);
    std::cout << "  获得道具：手榴弹 x1" << std::endl;
    m_hero->addItem(std::make_unique<Grenade>());
    waitKey();

    // 第三波：巨龙（Boss）
    startWave(3);

    showGameOver();
}


// ==================== 波次管理 ====================

void Game::startWave(int wave) {
    m_wave = wave;
    m_message = "第" + std::to_string(wave) + "波";

    // 根据波次创建不同的怪物（多态：基类指针指向派生类对象）
    switch (wave) {
    case 1:
        m_monster = std::make_unique<Slime>();
        break;
    case 2:
        m_monster = std::make_unique<Goblin>();
        break;
    case 3:
        m_monster = std::make_unique<Dragon>();
        break;
    }

    m_state = State::Running;
    handleBattle();
}

void Game::handleBattle() {
    while (m_state == State::Running) {
        // 1. 渲染
        render();

        // 2. 重置防御buff
        m_hero->setDefBuff(false);
        if (m_monster) m_monster->setDefBuff(false);

        // 3. 玩家行动
        handlePlayerAction();
        if (m_state != State::Running) break;

        // 4. 检查怪物是否存活
        if (!m_monster->isAlive()) {
            checkBattleResult();
            break;
        }

        // 5. 怪物行动
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        m_message = m_monster->getName() + " 的行动...";
        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        handleMonsterAction();
        if (m_state != State::Running) break;

        // 6. 检查英雄是否存活
        if (!m_hero->isAlive()) {
            m_state = State::Defeat;
            break;
        }
    }
}


// ==================== 玩家行动 ====================

void Game::handlePlayerAction() {
    m_message = "选择行动：1.攻击  2.技能  3.防御  4.道具  Q.退出";

    int key = _getch();

    switch (key) {
    case '1': {
        // 普通攻击
        int dmg = m_hero->attack();
        applyDamage(*m_monster, dmg);
        m_message = "你对 " + m_monster->getName() + " 造成了 " +
                     std::to_string(calcDefense(*m_monster, dmg)) + " 点伤害！";
        break;
    }
    case '2': {
        // 技能选择
        clearScreen();
        setColor(11);
        std::cout << "\n  ====== 选择技能 ======" << std::endl;
        resetColor();
        std::cout << "  1. 强力打击 (5MP) - 2倍攻击力伤害" << std::endl;
        std::cout << "  2. 治愈术   (8MP) - 恢复25点HP" << std::endl;
        std::cout << "  当前MP: " << m_hero->getMp() << std::endl;

        int skillKey = _getch();
        if (skillKey == '1') {
            int dmg = m_hero->powerStrike();
            if (dmg == -1) {
                m_message = "MP不足！无法使用强力打击";
            } else {
                applyDamage(*m_monster, dmg);
                m_message = "强力打击造成 " +
                            std::to_string(calcDefense(*m_monster, dmg)) + " 点伤害！";
            }
        } else if (skillKey == '2') {
            int result = m_hero->healSpell();
            if (result == -1) {
                m_message = "MP不足！无法使用治愈术";
            } else {
                m_message = "治愈术恢复了25点HP！";
            }
        } else {
            m_message = "取消技能选择";
        }
        break;
    }
    case '3': {
        m_hero->defend();
        m_message = "你进入防御姿态，本回合受到的伤害减半！";
        break;
    }
    case '4': {
        // 使用道具
        if (m_hero->getItemCount() == 0) {
            m_message = "背包已空！没有可用的道具";
            break;
        }

        clearScreen();
        setColor(13);
        std::cout << "\n  ====== 选择道具 ======" << std::endl;
        resetColor();
        for (int i = 0; i < m_hero->getItemCount(); ++i) {
            auto& item = m_hero->getInventory()[i];
            std::cout << "  " << (i + 1) << ". ";
            item->display();
        }
        std::cout << "  其他键. 取消" << std::endl;

        int itemKey = _getch();
        int idx = itemKey - '1';
        if (idx >= 0 && idx < m_hero->getItemCount()) {
            auto& item = m_hero->getInventory()[idx];

            // 手榴弹需要特殊处理（对怪物造成伤害）
            auto* grenade = dynamic_cast<Grenade*>(item.get());
            if (grenade) {
                applyDamage(*m_monster, grenade->getDamage());
                m_message = "手榴弹对 " + m_monster->getName() + " 造成了 " +
                            std::to_string(grenade->getDamage()) + " 点伤害！";
            }

            m_hero->useItem(idx, *this);  // 多态调用
        } else {
            m_message = "取消使用道具";
        }
        break;
    }
    case 'q': case 'Q': case 27:
        m_state = State::Quit;
        return;
    default:
        m_message = "无效选择，请按1-4选择行动";
        break;
    }
}


// ==================== 怪物行动 ====================

void Game::handleMonsterAction() {
    // 多态调用：不同怪物有不同的takeAction实现
    int rawDmg = m_monster->takeAction(*this);
    if (rawDmg > 0) {
        applyDamage(*m_hero, rawDmg);
        int actualDmg = calcDefense(*m_hero, rawDmg);
        m_message += " | " + m_monster->getName() + " 造成了 " +
                     std::to_string(actualDmg) + " 点伤害！";
    } else if (rawDmg == 0 && m_monster->getDef() > 0) {
        m_message += " | " + m_monster->getName() + " 进入防御姿态";
    }
}


// ==================== 战斗结算 ====================

void Game::applyDamage(Character& target, int rawDamage) {
    int actualDmg = calcDefense(target, rawDamage);
    target.takeDamage(actualDmg);
}

int Game::calcDefense(const Character& target, int rawDamage) const {
    int dmg = rawDamage - target.getDef() / 2;
    if (dmg < 1) dmg = 1;
    return dmg;
}

void Game::checkBattleResult() {
    if (!m_monster->isAlive()) {
        m_monster->onDefeated();
        m_totalExp += m_monster->getExpReward();
        m_state = State::Victory;
        m_message = "战斗胜利！";
    }
}

void Game::showGameOver() {
    clearScreen();
    if (m_state == State::Victory) {
        setColor(14);
        std::cout << R"(
    ╔══════════════════════════════════════╗
    ║      ★  胜 利 ！ ★                 ║
    ║   你击败了所有怪物，拯救了王国！    ║
    ╚══════════════════════════════════════╝
        )" << std::endl;
        resetColor();
        std::cout << "  总经验: " << m_totalExp << std::endl;
        std::cout << "  剩余HP: " << m_hero->getHp() << "/" << m_hero->getMaxHp() << std::endl;
    } else if (m_state == State::Defeat) {
        setColor(12);
        std::cout << R"(
    ╔══════════════════════════════════════╗
    ║      †  战 败  †                   ║
    ║   勇者倒下了...                    ║
    ╚══════════════════════════════════════╝
        )" << std::endl;
        resetColor();
        std::cout << "  到达第 " << m_wave << " 波" << std::endl;
        std::cout << "  总经验: " << m_totalExp << std::endl;
    } else {
        std::cout << "  游戏已退出，总经验: " << m_totalExp << std::endl;
    }

    std::cout << "\n  感谢游玩！" << std::endl;
    waitKey();
}


// ==================== 画面渲染 ====================

void Game::render() const {
    clearScreen();

    // 标题
    setColor(11);
    std::cout << "══════ RPG BATTLE  第 " << m_wave << " 波 ══════" << std::endl;
    resetColor();

    // 角色信息
    setColor(14);
    std::cout << "  ";
    m_monster->display();
    std::cout << std::endl;
    resetColor();

    // VS分隔
    std::cout << "         ⚔  VS  ⚔" << std::endl;

    setColor(10);
    std::cout << "  ";
    m_hero->display();
    std::cout << std::endl;
    resetColor();

    std::cout << "────────────────────────────────────────" << std::endl;

    // 消息
    setColor(14);
    std::cout << "  " << m_message << std::endl;
    resetColor();

    setColor(8);
    std::cout << "  1.攻击  2.技能  3.防御  4.道具  Q.退出" << std::endl;
    resetColor();
}


// ==================== 标题画面 ====================

void Game::showTitle() {
    clearScreen();
    setColor(14);
    std::cout << R"(
    ╔══════════════════════════════════════╗
    ║      RPG BATTLE  回合制战斗         ║
    ║    C++ 面向对象课程设计项目         ║
    ╚══════════════════════════════════════╝
    )" << std::endl;
    resetColor();

    std::cout << "\n  背景故事：" << std::endl;
    std::cout << "  王国被魔物侵袭，勇者踏上征途..." << std::endl;
    std::cout << "  第1波：击败史莱姆  第2波：击败哥布林" << std::endl;
    std::cout << "  第3波：击败巨龙（BOSS）" << std::endl;
    std::cout << "\n  操作：数字键选择行动，击败全部3波怪物即可胜利！" << std::endl;
}


// ==================== 辅助方法 ====================

void Game::clearScreen() const {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPos = { 0, 0 };
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hCon, &csbi);
    DWORD written;
    FillConsoleOutputCharacter(hCon, ' ', csbi.dwSize.X * csbi.dwSize.Y,
                                cursorPos, &written);
    FillConsoleOutputAttribute(hCon, csbi.wAttributes,
                                csbi.dwSize.X * csbi.dwSize.Y,
                                cursorPos, &written);
    SetConsoleCursorPosition(hCon, cursorPos);
}

void Game::setColor(int color) const {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Game::resetColor() const {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

void Game::waitKey(const std::string& msg) const {
    std::cout << "\n  " << msg << std::endl;
    _getch();
}
