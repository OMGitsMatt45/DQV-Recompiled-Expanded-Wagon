#pragma once

// The regular party always has at least one member outside the wagon.
// The two extra records hold story guests independently of that limit.
namespace wagon {
    inline constexpr int regular = 12;
    inline constexpr int guests = 2;
    inline constexpr int total = regular + guests;
    inline constexpr int inside = regular - 1;
    inline constexpr int active = 4;

    // In the European character table, these are the two non-battling
    // followers. The daughter (14) is a full party member.
    inline constexpr bool guest(int playerIndex) {
        return playerIndex == 8 || playerIndex == 15;
    }

}
