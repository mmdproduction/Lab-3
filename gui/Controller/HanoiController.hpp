#pragma once
#include "HanoiModel.hpp"
#include "HanoiView.hpp"


class HanoiController {
    HanoiModel& model_;

public:
    explicit HanoiController(HanoiModel& m) : model_(m) {}

    void bind(HanoiView& view) {
        view.onSolve     = [this, &view] { onSolve(view);};
        view.onPrev      = [this] { onPrev(); };
        view.onNext      = [this] { onNext(); };
        view.onPlayStop  = [this] { onPlayStop();};
        view.onSpeedUp   = [this] { onSpeedUp(); };
        view.onSpeedDown = [this] { onSpeedDown(); };
        view.onDiskPlus  = [this, &view] { onDiskPlus(view);};
        view.onDiskMinus = [this, &view] { onDiskMinus(view);};
    }

    void update(float dt, HanoiView& view) {
        std::lock_guard lock(model_.mutex);
        if (!model_.autoPlaying || !model_.solved) return;

        model_.autoTimer += dt;
        float interval = 1.0f / model_.autoSpeed;

        if (model_.autoTimer >= interval) {
            model_.autoTimer = 0.0f;
            if (model_.currentStep < model_.totalSteps()) {
                ++model_.currentStep;
            } else {
                model_.autoPlaying = false;
                view.setPlayButtonText("▶ Авто");
            }
        }
    }

private:
    void onSolve(HanoiView& view) {
        std::lock_guard lock(model_.mutex);
        model_.autoPlaying = false;
        view.setPlayButtonText("Авто");
        model_.hanoi.solve(model_.diskCount);
        model_.buildSnapshots();
        model_.currentStep = 0;
        model_.autoTimer   = 0.0f;
        model_.solved      = true;
        view.refreshHistory();
        view.refreshDiskCount();
        view.refreshSpeed();
    }

    void onPrev() {
        std::lock_guard lock(model_.mutex);
        if (!model_.solved || model_.currentStep <= 0) return;
        model_.autoPlaying = false;
        --model_.currentStep;
    }

    void onNext() {
        std::lock_guard lock(model_.mutex);
        if (!model_.solved) return;
        model_.autoPlaying = false;
        if (model_.currentStep < model_.totalSteps())
            ++model_.currentStep;
    }

    void onPlayStop() {
        std::lock_guard lock(model_.mutex);
        if (!model_.solved) return;

        if (!model_.autoPlaying && model_.currentStep >= model_.totalSteps())
            model_.currentStep = 0;
        model_.autoPlaying = !model_.autoPlaying;
        model_.autoTimer   = 0.0f;
    }

    void onSpeedUp() {
        std::lock_guard lock(model_.mutex);
        model_.autoSpeed = std::min(model_.autoSpeed + 0.5f, 10.0f);
    }

    void onSpeedDown() {
        std::lock_guard lock(model_.mutex);
        model_.autoSpeed = std::max(model_.autoSpeed - 0.5f, 0.5f);
    }

    void onDiskPlus(HanoiView& view) {
        std::lock_guard lock(model_.mutex);
        if (model_.diskCount < 12) ++model_.diskCount;
        view.refreshDiskCount();
    }

    void onDiskMinus(HanoiView& view) {
        std::lock_guard lock(model_.mutex);
        if (model_.diskCount > 1) --model_.diskCount;
        view.refreshDiskCount();
    }
};