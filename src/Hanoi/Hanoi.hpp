#include "Sequence.hpp"
#include "Stack.hpp"

struct Move {
    int from;
    int to;
    int disk;
};


template<template<typename> class Container>
class Hanoi {
private:
    Stack<int, Container> pegs_[3];
    ArraySequence<Move> history_;  
    
    void moveDisk(int from, int to) {
        if (pegs_[from].isEmpty()) {
            throw std::logic_error("No disk on source peg");
        }
        
        int disk = pegs_[from].top();
        
        if (!pegs_[to].isEmpty() && pegs_[to].top() < disk) {
            throw std::logic_error("Cannot place larger disk on smaller");
        }
        
        pegs_[from].pop();
        pegs_[to].push(disk);
        

        history_.append(Move{from, to, disk});
    }
    
    void move_(int n, int from, int to, int via) {
        if (n <= 0) return;
        
        if (n == 1) {
            moveDisk(from, to);
        } else {
            move_(n - 1, from, via, to);
            move_(1, from, to, via);
            move_(n - 1, via, to, from);
        }
    }
    
public:
    Hanoi() = default;
    
    void solve(int n) {
        while (history_.getLength() > 0) {
            history_.popAt(history_.getLength() - 1);
        }
        
        for (int i = 0; i < 3; ++i) {
            while (!pegs_[i].isEmpty()) {
                pegs_[i].pop();
            }
        }
        
        for (int i = n; i > 0; --i) {
            pegs_[0].push(i);
        }
        
        if (n > 0) {
            move_(n, 0, 2, 1);
        }
    }
    
    const ArraySequence<Move>& history() const {
        return history_;
    }
};