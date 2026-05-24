#pragma once
#include "Stack.hpp"
#include "Sequence.hpp"


struct Move {
    int disk;
    int from;
    int to;
};


template<template<typename> class Container>
class Hanoi {
    private:

    Stack<int, Container> pegs_[3];
    ArraySequence<Move> history_;

    void move_(int n, int src, int dst, int aux) {
        if (n == 0) return;

        move_(n - 1, src, aux, dst);   

        int disk = pegs_[src].top();
        pegs_[src].pop();
        pegs_[dst].push(disk);
        history_.append(Move{disk, src, dst});

        move_(n - 1, aux, dst, src);   
    }

    public:


    void solve(int n) {
        history_.clear();

        for (int i = 0; i < 3; ++i) {
            pegs_[i] = Stack<int, Container>();
        }

        for (int disk = n - 1; disk >= 0; --disk) {
            pegs_[0].push(disk);
        }

        move_(n, 0, 2, 1);
    }

    const ArraySequence<Move>& history() const { return history_; }

    const Stack<int, Container>& peg(int index) const { return pegs_[index]; }
};