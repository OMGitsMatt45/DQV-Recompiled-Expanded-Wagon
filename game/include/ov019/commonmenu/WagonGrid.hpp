#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/status/Wagon.hpp"

namespace wagon {
// Each selector has two rows. A full wagon also needs a Bag or All button.
// Keep the original spacing until seven 32px icons must fit on the 256px screen.
constexpr int columns(int choices) {
    return choices <= 10 ? 5 : (choices + 1) / 2;
}

struct Grid {
    int choices;
    int top;

    constexpr int x(int i) const {
        return 16 + i % columns(choices) * (columns(choices) > 6 ? 32 : 40);
    }
    constexpr int y(int i) const {
        return top + i / columns(choices) * 40;
    }
    constexpr int width() const {
        return choices > 10 ? 256 : 224;
    }

    // Each template owns its cells because MenuItem keeps their address.
    void bind(menu::MenuItem* item, MENUITEM_DATA (&cells)[total + 1], int selected, int cursorOffset) const {
        for (int i = 0; i < choices; ++i) {
            cells[i] = {1, 2, static_cast<short>(x(i) + 4), static_cast<short>(y(i) + cursorOffset), 32, 24};
        }
        item->setMenuItem(cells, columns(choices), 2, choices);
        item->active_ = selected;
    }
};
static_assert(columns(regular + 1) == 7 && Grid{regular + 1, 72}.x(6) + 32 <= 256);
}
