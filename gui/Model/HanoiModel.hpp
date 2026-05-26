#pragma once
#include "Hanoi.hpp"
#include "Sequence.hpp"
#include <atomic>
#include <mutex>
#include <vector>


struct PegSnapshot {
    std::vector<int> pegs[3];
};


struct HanoiModel {
    Hanoi<ArraySequence> hanoi;

    int diskCount   = 3;
    std::atomic<bool> solved{false};
    int currentStep = 0;

    bool  autoPlaying   = false;
    float autoSpeed     = 1.0f;  
    float autoTimer     = 0.0f;   

    std::vector<PegSnapshot> snapshots;
    std::mutex mutex;

    void buildSnapshots() {
        snapshots.clear();

        int n = diskCount;

        PegSnapshot initial;
        for (int d = n - 1; d >= 0; --d)
            initial.pegs[0].push_back(d);
        snapshots.push_back(std::move(initial));

        const auto& hist = hanoi.history();
        for (size_t i = 0; i < hist.getLength(); ++i) {
            const Move& mv = hist.get(i);
            PegSnapshot next = snapshots[i];
            int disk = next.pegs[mv.from].back();
            next.pegs[mv.from].pop_back();
            next.pegs[mv.to].push_back(disk);
            snapshots.push_back(std::move(next));
        }
    }

    const PegSnapshot& currentSnapshot() const {
        return snapshots[currentStep];
    }

    int totalSteps() const {
        return static_cast<int>(hanoi.history().getLength());
    }
};