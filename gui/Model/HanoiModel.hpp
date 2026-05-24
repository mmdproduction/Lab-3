#pragma once
#include "Hanoi.hpp"
#include "Sequence.hpp"
#include <atomic>
#include <mutex>


struct PegSnapshot {
    ArraySequence<int> pegs[3];
};


struct HanoiModel {
    Hanoi<ArraySequence> hanoi;

    int diskCount = 3;
    std::atomic<bool> solved{false};
    int currentStep = 0;

    ArraySequence<PegSnapshot> snapshots;

    std::mutex mutex;

    void buildSnapshots() {
        snapshots.clear();

        int n = diskCount;

       
        PegSnapshot initial;
        for (int d = n - 1; d >= 0; --d)
            initial.pegs[0].append(d);
        snapshots.append(initial);

        
        const auto& hist = hanoi.history();
        for (size_t i = 0; i < hist.getLength(); ++i) {
            const Move& mv = hist.get(i);


            const PegSnapshot& prev = snapshots.get(i);
            PegSnapshot next;
            for (int p = 0; p < 3; ++p)
                for (size_t d = 0; d < prev.pegs[p].getLength(); ++d)
                    next.pegs[p].append(prev.pegs[p].get(d));

           
            int srcLen = static_cast<int>(next.pegs[mv.from].getLength());
            int disk   = next.pegs[mv.from].get(srcLen - 1);
            next.pegs[mv.from].popAt(srcLen - 1);
            next.pegs[mv.to].append(disk);

            snapshots.append(next);
        }
    }


    const PegSnapshot& currentSnapshot() const {
        return snapshots.get(currentStep);
    }
};