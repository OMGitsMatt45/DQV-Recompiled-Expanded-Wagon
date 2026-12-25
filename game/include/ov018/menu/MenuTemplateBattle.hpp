#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    struct TOUCHRECT;
}

// battle menu item layouts
void setupBattleCancel(menu::MenuItem* menuItem);                          // cancel button
void setupBattleFightCancel(menu::MenuItem* menuItem);                          // cancel button (attack)
void setupBattleMenuIcon2x2(menu::MenuItem* menuItem, int max, int active);     // command icons (2x2)
void setupBattleMagic2x3(menu::MenuItem* menuItem, int max);                  // magic list (2x3)
void setupBattleTactics3x2(menu::MenuItem* menuItem, int active);              // tactics (3x2)
void setupBattleParty2x2(menu::MenuItem* menuItem, int max);                  // party targets (2x2)
void setupBattleArrayMenu2x1(menu::MenuItem* menuItem, int active);              // array menu (2x1)
void setupBattleTacticsChange5x1(menu::MenuItem* menuItem, int active, int max);     // tactics characters (5x1)
void setupBattleArrayChange4x1(menu::MenuItem* menuItem, int active, int max);     // array change members (4x1)
void setupBattleArrayChangeTo4x1(menu::MenuItem* menuItem, int active, int max);     // array change carriage (4x1)
// The bottom window is 224 pixels wide, next to the cancel button.
// Keep the original spacing for small parties. Use identical coordinates for
// the portraits, keyboard cursor, and hit boxes when fitting all 12 members.
namespace battleFormation {
    constexpr int columns(int count) { return count > 8 ? 6 : 5; }
    constexpr int x(int i, int count) {
        // Portraits snap to 8-pixel tiles. Leave the frame tiles free
        // on both sides for the edge numbers and condition marks.
        return 16 + (i % columns(count)) * (count > 8 ? 32 : 40);
    }
    constexpr int y(int i, int count) { return 104 + i / columns(count) * 40; }
}
void setupBattleArrayAll(menu::MenuItem* menuItem, int active, int count);
void setupBattleEnemyIcons(menu::MenuItem* menuItem, int active, menu::TOUCHRECT* rect, int count);   // monster icons
void setupBattleEnemyRect(menu::MenuItem* menuItem);                          // monster area
void setupBattlePageArrow(menu::MenuItem* menuItem, int active, int max, int x, int y);   // page arrows
