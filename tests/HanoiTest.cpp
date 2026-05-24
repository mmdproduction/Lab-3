#include <gtest/gtest.h>
#include "Hanoi.hpp"

template<template<typename> class C>
static bool isSolved(const Hanoi<C>& h, int n) {

    if (static_cast<int>(h.history().getLength()) != (1 << n) - 1)
        return false;

    for (size_t i = 0; i < h.history().getLength(); ++i) {
        const Move& m = h.history().get(i);
        if (m.from < 0 || m.from > 2) return false;
        if (m.to   < 0 || m.to   > 2) return false;
        if (m.disk < 0 || m.disk >= n) return false;
        if (m.from == m.to) return false;
    }
    return true;
}

TEST(HanoiTest, MoveCount_1) {
    Hanoi<ArraySequence> h;
    h.solve(1);
    EXPECT_EQ(h.history().getLength(), 1u);
}
 
TEST(HanoiTest, MoveCount_2) {
    Hanoi<ArraySequence> h;
    h.solve(2);
    EXPECT_EQ(h.history().getLength(), 3u);
}
 
TEST(HanoiTest, MoveCount_3) {
    Hanoi<ArraySequence> h;
    h.solve(3);
    EXPECT_EQ(h.history().getLength(), 7u);
}
 
// TEST(HanoiTest, MoveCount_N) {
//     for (int n = 1; n <= 8; ++n) {
//         Hanoi<ArraySequence> h;
//         h.solve(n);
//         size_t expected = (1u << n) - 1;
//         EXPECT_EQ(h.history().getLength(), expected) << "n=" << n;
//     }
// }
 
// TEST(HanoiTest, ValidMoves) {
//     Hanoi<ArraySequence> h;
//     h.solve(4);
//     for (size_t i = 0; i < h.history().getLength(); ++i) {
//         const Move& m = h.history().get(i);
//         EXPECT_NE(m.from, m.to);
//         EXPECT_GE(m.from, 0); EXPECT_LE(m.from, 2);
//         EXPECT_GE(m.to,   0); EXPECT_LE(m.to,   2);
//         EXPECT_GE(m.disk, 0); EXPECT_LT(m.disk, 4);
//     }
// }
 
// TEST(HanoiTest, NeverPlaceLargerOnSmaller) {
//     Hanoi<ArraySequence> h;
//     int n = 5;
//     h.solve(n);
//     int top[3] = {-1, -1, -1};

//     ArraySequence<int> pegs[3]; 
//     for (int d = n - 1; d >= 0; --d)
//         pegs[0].append(d);
 
//     for (size_t i = 0; i < h.history().getLength(); ++i) {
//         const Move& m = h.history().get(i);
//         int src = m.from, dst = m.to;
 
//         size_t srcLen = pegs[src].getLength();
//         ASSERT_GT(srcLen, 0u) << "Попытка снять с пустого стержня на шаге " << i;
//         int disk = pegs[src].get(srcLen - 1);
//         EXPECT_EQ(disk, m.disk) << "Диск на вершине не совпадает на шаге " << i;

//         size_t dstLen = pegs[dst].getLength();
//         if (dstLen > 0) {
//             int topDst = pegs[dst].get(dstLen - 1);
//             EXPECT_GT(topDst, disk) << "Больший диск " << disk
//                 << " кладётся на меньший " << topDst << " на шаге " << i;
//         }
 
//         pegs[src].popAt(srcLen - 1);
//         pegs[dst].append(disk);
//     }
// }
 
// TEST(HanoiTest, AllDisksOnPeg2) {

//     Hanoi<ArraySequence> h;
//     int n = 4;
//     h.solve(n);
 
//     ArraySequence<int> pegs[3];
//     for (int d = n - 1; d >= 0; --d)
//         pegs[0].append(d);
 
//     for (size_t i = 0; i < h.history().getLength(); ++i) {
//         const Move& m = h.history().get(i);
//         size_t srcLen = pegs[m.from].getLength();
//         int disk = pegs[m.from].get(srcLen - 1);
//         pegs[m.from].popAt(srcLen - 1);
//         pegs[m.to].append(disk);
//     }
 

//     EXPECT_EQ(pegs[0].getLength(), 0u);
//     EXPECT_EQ(pegs[1].getLength(), 0u);
 

//     ASSERT_EQ(pegs[2].getLength(), static_cast<size_t>(n));
//     for (int k = 0; k < n; ++k)
//         EXPECT_EQ(pegs[2].get(k), n - 1 - k) << "Неверный диск на позиции " << k;
// }
 
// TEST(HanoiTest, ListSequenceContainer) {

//     Hanoi<ListSequence> h;
//     h.solve(3);
//     EXPECT_EQ(h.history().getLength(), 7u);
// }
 
// TEST(HanoiTest, SolveZeroDisks) {
//     Hanoi<ArraySequence> h;
//     h.solve(0);
//     EXPECT_EQ(h.history().getLength(), 0u);
// }
 
// TEST(HanoiTest, ResolveAfterSolve) {
    
//     Hanoi<ArraySequence> h;
//     h.solve(3);
//     h.solve(2);
//     EXPECT_EQ(h.history().getLength(), 3u);
// }