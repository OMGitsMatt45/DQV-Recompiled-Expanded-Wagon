#include "main/profile/WagonSave.hpp"
#include <algorithm>
#include <cassert>
#include <cstring>
#include <iostream>
#include <iterator>
#include <random>

// The fields consumed by the codec, with canaries around the extension.
// ProfileCollect.cpp independently checks the size of the actual game record.
struct AssetFields {
    unsigned short ALL_MEMBER[10];
    unsigned int ALL_MEMBER_FLAG[10];
    int OUTSIDE_MEMBER[4], INSIDE_MEMBER[7], BACKSIDE_MEMBER[2];
    unsigned char before, __reserve[28], after;
};
using wagon::SavedParty;

static SavedParty blank() {
    SavedParty r;
    std::fill_n(r.front, wagon::active, -1);
    std::fill_n(r.reserve, wagon::inside, -1);
    std::fill_n(r.rear, wagon::guests, -1);
    return r;
}
static bool same(const SavedParty& a, const SavedParty& b) {
    return std::equal(std::begin(a.players), std::end(a.players), b.players) &&
           std::equal(std::begin(a.flags), std::end(a.flags), b.flags) &&
           std::equal(std::begin(a.front), std::end(a.front), b.front) &&
           std::equal(std::begin(a.reserve), std::end(a.reserve), b.reserve) &&
           std::equal(std::begin(a.rear), std::end(a.rear), b.rear);
}
int main() {
    static_assert(wagon::regular == 12 && wagon::active == 4 && wagon::guests == 2);
    constexpr unsigned short ids[] = {1,4,9,10,13,14,19,11,12,214,142,145,8,15};
    std::mt19937 random(45);
    unsigned cases = 0;
    for (int population = 1; population <= wagon::regular; ++population) {
        for (int active = 1; active <= std::min(population, wagon::active); ++active) {
            for (int guests = 0; guests <= wagon::guests; ++guests) {
                for (int trial = 0; trial < 32; ++trial) {
                    auto src = blank();
                    int positions[] = {0,1,2,3,4,5,6,7,8,9,10,11};
                    std::shuffle(std::begin(positions), std::end(positions), random);
                    for (int j = 0; j < population; ++j) {
                        const int slot = positions[j];
                        src.players[slot] = ids[j];
                        src.flags[slot] = static_cast<unsigned int>(random()) | 1u;
                        if (j < active) src.front[j] = slot;
                        else src.reserve[j-active] = slot;
                    }
                    for (int j = 0; j < guests; ++j) {
                        const int slot = 13 - j;
                        src.rear[j] = slot;
                        src.players[slot] = ids[12+j];
                        src.flags[slot] = 1;
                    }
                    AssetFields data{};
                    data.before = 0xa3;
                    data.after = 0x51;
                    src.write(data);
                    SavedParty dst;
                    assert(data.before == 0xa3 && data.after == 0x51);
                    assert(dst.read(data, 232) && same(src, dst));
                    ++cases;
                }
            }
        }
    }
    auto old = blank();
    old.players[0] = 1;
    old.players[8] = 14;
    old.players[9] = 8;
    old.flags[0] = old.flags[8] = old.flags[9] = 1;
    old.front[0] = 0;
    old.reserve[0] = 8;
    old.rear[0] = 9;
    AssetFields data{};
    old.write(data);
    std::memset(data.__reserve, 0xd5, sizeof(data.__reserve));
    SavedParty converted;
    assert(converted.read(data, 232));
    assert(converted.reserve[0] == 8 && converted.players[8] == 14);
    assert(converted.rear[0] == 12 && converted.players[12] == 8 && !converted.players[9]);
    converted.write(data);
    SavedParty check;
    assert(check.read(data, 232) && same(converted, check));
    auto bad = data;
    bad.__reserve[3] = 2;
    assert(!check.read(bad, 232));
    bad = data;
    bad.INSIDE_MEMBER[0] = 0;
    assert(!check.read(bad, 232));
    bad = data;
    bad.OUTSIDE_MEMBER[0] = 14;
    assert(!check.read(bad, 232));
    bad = data;
    bad.ALL_MEMBER[0] = 232;
    assert(!check.read(bad, 232));
    bad = data;
    bad.__reserve[24] = 255;
    assert(!check.read(bad, 232));
    std::cout << cases << " round trips plus legacy and invalid-record checks passed.\n";
}
