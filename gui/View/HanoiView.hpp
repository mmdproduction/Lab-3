#pragma once
#include "HanoiModel.hpp"
#include "HanoiBoardWidget.hpp"
#include "UI.hpp"


class HanoiView {
    HanoiModel& model_;

    float x_, y_, w_, h_;
    float pad_  = 20.f;
    float btnW_ = 140.f, btnH_ = 35.f;


    static constexpr float BOARD_RATIO = 0.55f;

    float boardH_;   
    float panelH_;   

    HanoiBoardWidget board_;

    UIButton btnSolve_;
    UIButton btnPrev_;
    UIButton btnNext_;
    UIList   historyList_;

    const glm::vec4 COLOR_BG = {0.15f, 0.15f, 0.18f, 1.f};

public:
    std::function<void()> onSolve;
    std::function<void()> onPrev;
    std::function<void()> onNext;

    HanoiView(HanoiModel& m, float x, float y, float w, float h)
        : model_(m), x_(x), y_(y), w_(w), h_(h)
        , boardH_(h * BOARD_RATIO)
        , panelH_(h * (1.f - BOARD_RATIO))

        , board_(x + w / 2.f,
                 y + panelH_ + boardH_ / 2.f,
                 w, boardH_, m)

        , btnSolve_(x + pad_ + btnW_ / 2.f,
                    y + btnH_ / 2.f + pad_,
                    btnW_, btnH_, {0.3f, 0.6f, 0.3f, 1.f}, "Решить", {1,1,1})
        , btnPrev_ (x + pad_ * 2.f + btnW_ * 1.5f,
                    y + btnH_ / 2.f + pad_,
                    btnW_, btnH_, {0.3f, 0.4f, 0.7f, 1.f}, "? Назад", {1,1,1})
        , btnNext_ (x + pad_ * 3.f + btnW_ * 2.5f,
                    y + btnH_ / 2.f + pad_,
                    btnW_, btnH_, {0.3f, 0.4f, 0.7f, 1.f}, "Вперёд ?", {1,1,1})

        , historyList_(x + w / 2.f,
                       y + pad_ * 2.f + btnH_ + (panelH_ - btnH_ - pad_ * 3.f) / 2.f,
                       w - pad_ * 2.f,
                       panelH_ - btnH_ - pad_ * 3.f)
    {
        historyList_.setShowScrollbar(true);
    }

    void onEvent(EventSystem& events) {
        btnSolve_.onEvent(events);
        btnPrev_ .onEvent(events);
        btnNext_ .onEvent(events);
        historyList_.onEvent(events);

        if (btnSolve_.isPressed && onSolve) onSolve();
        if (btnPrev_ .isPressed && onPrev)  onPrev();
        if (btnNext_ .isPressed && onNext)  onNext();
    }

    void draw(Renderer& r, TextRenderer& tr) {
        r.begin();
        tr.begin();

        r.draw({x_, y_}, {w_, h_}, COLOR_BG);

        tr.drawText("Ханойские башни",
                    x_ + w_ / 2.f - 80.f,
                    y_ + h_ - 28.f, 1.f, {0.9f, 0.9f, 0.9f});

        if (model_.solved) {
            std::string info = std::format("Шаг {}/{}",
                model_.currentStep,
                model_.hanoi.history().getLength());
            tr.drawText(info, x_ + w_ - 180.f, y_ + h_ - 28.f, 1.f, {0.7f, 0.9f, 0.7f});
        }

        btnSolve_.draw(r, tr);
        btnPrev_ .draw(r, tr);
        btnNext_ .draw(r, tr);

        r.end();
        tr.end();

        historyList_.draw(r, tr);

        board_.draw(r, tr);
    }

    void update(float dt) {
        btnSolve_.update(dt);
        btnPrev_ .update(dt);
        btnNext_ .update(dt);
    }

    void refreshHistory() {
        historyList_.clearItems();
        const auto& hist = model_.hanoi.history();
        for (size_t i = 0; i < hist.getLength(); ++i) {
            const Move& mv = hist.get(i);
            std::string line = std::format("{}  {}?{}  диск {}",
                i + 1, mv.from, mv.to, mv.disk);
            historyList_.addItem(line);
        }
    }
};