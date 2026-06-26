/**
 * @file main.cpp
 * @brief RPG回合制战斗游戏 - 程序入口
 *
 * C++ 面向对象课程设计项目
 *
 * 类继承体系（2层继承 + 1个基类分支）：
 *   Entity (抽象基类 - virtual display())
 *   ├── Character (抽象 - virtual takeAction())
 *   │   ├── Hero (玩家角色)
 *   │   └── Monster (抽象 - virtual takeAction())
 *   │       ├── Slime  (史莱姆 - 随机攻击)
 *   │       ├── Goblin (哥布林 - 攻击/暴击/防御)
 *   │       └── Dragon (巨龙 - 龙息/激怒)
 *   └── Item (抽象 - virtual use())
 *       ├── Potion  (治疗药水)
 *       └── Grenade (手榴弹)
 *
 * 多态体现：
 *   1. std::unique_ptr<Monster> 指向不同派生类对象
 *   2. std::vector<std::unique_ptr<Item>> 存储不同道具
 *   3. takeAction() 根据怪物类型执行不同AI逻辑
 *
 * 编译环境：Visual Studio Community 2022 (x64) / MSVC 19.x
 * 编译命令（VS Developer Command Prompt）：
 *   cl /EHsc /std:c++17 /utf-8 /Fe:RPGame.exe main.cpp Entity.cpp Character.cpp Game.cpp
 */

#include "Game.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleTitleW(L"RPG Battle - C++ OOP Course Project");

    Game game;
    game.run();

    return 0;
}
