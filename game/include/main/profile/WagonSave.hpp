#pragma once
#include "main/status/Wagon.hpp"

namespace wagon {
// Only the party references expand. Character stats/items already have their own
// records. Keep the original 0x3c00-byte banks, offsets and profile checksum.
// PROFILE_ASSETS::__reserve: WGN + version, four player IDs, four LE32 flags,
// and four reserve order entries (control slot + 1, with 0 denoting empty).
struct SavedParty {
    unsigned short players[total]{};
    unsigned int flags[total]{};
    int front[active]{};
    int reserve[inside]{};
    int rear[guests]{};

    static constexpr int baseSlots = 10;
    static constexpr int baseReserve = 7;
    static_assert(total == baseSlots + 4 && inside == baseReserve + 4);
    static_assert(sizeof(unsigned int) == 4);

    template<class Assets> void write(Assets& a) const {
        auto& ext = a.__reserve;
        static_assert(sizeof(ext) == 28);
        ext[0] = 'W';
        ext[1] = 'G';
        ext[2] = 'N';
        ext[3] = 1;
        for (int i = 0; i < baseSlots; ++i) {
            a.ALL_MEMBER[i] = players[i];
            a.ALL_MEMBER_FLAG[i] = flags[i];
        }
        for (int i = 0; i < active; ++i) a.OUTSIDE_MEMBER[i] = front[i];
        for (int i = 0; i < baseReserve; ++i) a.INSIDE_MEMBER[i] = reserve[i];
        for (int i = 0; i < guests; ++i) a.BACKSIDE_MEMBER[i] = rear[i];
        for (int j = 0; j < 4; ++j) {
            ext[4+j] = static_cast<unsigned char>(players[baseSlots+j]);
            for (int b = 0; b < 4; ++b)
                ext[8+4*j+b] = static_cast<unsigned char>(flags[baseSlots+j] >> (8*b));
            ext[24+j] = static_cast<unsigned char>(reserve[baseReserve+j] + 1);
        }
    }

    template<class Assets> bool read(const Assets& a, int playerLimit) {
        const auto& ext = a.__reserve;
        const bool extended = ext[0] == 'W' && ext[1] == 'G' && ext[2] == 'N';
        if (extended && ext[3] != 1) return false;
        *this = SavedParty{};
        for (int i = 0; i < baseSlots; ++i) {
            players[i] = a.ALL_MEMBER[i];
            flags[i] = a.ALL_MEMBER_FLAG[i];
        }
        for (int i = 0; i < active; ++i) front[i] = a.OUTSIDE_MEMBER[i];
        for (int i = 0; i < baseReserve; ++i) reserve[i] = a.INSIDE_MEMBER[i];
        for (int i = 0; i < guests; ++i) rear[i] = a.BACKSIDE_MEMBER[i];
        for (int j = 0; j < 4; ++j) {
            reserve[baseReserve+j] = -1;
            if (!extended) continue;
            players[baseSlots+j] = ext[4+j];
            for (int b = 0; b < 4; ++b)
                flags[baseSlots+j] |= static_cast<unsigned int>(ext[8+4*j+b]) << (8*b);
            reserve[baseReserve+j] = int(ext[24+j]) - 1;
        }
        // Legacy slots 8/9 can also hold regulars such as the daughter.
        // Move only actual rear guests, keeping their appearance and order.
        if (!extended) {
            for (int i = 0; i < guests; ++i) {
                const int old = rear[i];
                if (old == -1) continue;
                if (old < 0 || old >= baseSlots || !players[old]) return false;
                rear[i] = regular + i;
                players[rear[i]] = players[old];
                flags[rear[i]] = flags[old];
                players[old] = 0;
                flags[old] = 0;
            }
        }
        bool seen[total]{};
        auto valid = [&](const auto& order, int low, int high) {
            bool ended = false;
            for (int slot : order) {
                if (slot == -1) {
                    ended = true;
                    continue;
                }
                if (ended || slot < low || slot >= high || seen[slot] || !players[slot]) return false;
                seen[slot] = true;
            }
            return true;
        };
        if (!valid(front, 0, regular) || !valid(reserve, 0, regular) ||
            !valid(rear, regular, total)) return false;
        for (int i = 0; i < total; ++i) {
            if (players[i] && guest(players[i]) != (i >= regular)) return false;
            if (players[i] >= playerLimit || seen[i] != (players[i] != 0) ||
                seen[i] != ((flags[i] & 1) != 0)) return false;
        }
        return true;
    }
};
}
