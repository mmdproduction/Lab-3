#pragma once
#include "HanoiModel.hpp"
#include "HanoiView.hpp"


class HanoiController {
    HanoiModel& model_;

public:
    explicit HanoiController(HanoiModel& m) : model_(m) {}

    void bind(HanoiView& view) {
        view.onSolve = [this, &view] { onSolve(view); };
        view.onPrev  = [this, &view] { onPrev(view);  };
        view.onNext  = [this, &view] { onNext(view);  };
    }

private:
    void onSolve(HanoiView& view) {
        std::lock_guard lock(model_.mutex);
        model_.hanoi.solve(model_.diskCount);
        model_.buildSnapshots();         
        model_.currentStep = 0;
        model_.solved = true;
        view.refreshHistory();
    }

    void onPrev(HanoiView&) {
        std::lock_guard lock(model_.mutex);
        if (!model_.solved || model_.currentStep <= 0) return;
        --model_.currentStep;
    }

    void onNext(HanoiView&) {
        std::lock_guard lock(model_.mutex);
        if (!model_.solved) return;
        int total = static_cast<int>(model_.hanoi.history().getLength());
        if (model_.currentStep < total)
            ++model_.currentStep;
    }
};