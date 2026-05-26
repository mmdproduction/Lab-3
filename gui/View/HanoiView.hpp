#pragma once
#include "HanoiModel.hpp"
#include "HanoiBoardUI.hpp"
#include "UI.hpp"


class HanoiView {
    HanoiModel& model_;

    float x_, y_, w_, h_;
    float pad_       = 12.f;
    float btnW_      = 120.f;
    float btnH_      = 32.f;
    float smallBtnW_ = 34.f;

    static constexpr float BOARD_RATIO = 0.58f;

    float boardH_;  
    float panelH_;  


    float panelBottom_; 
    float panelTop_;    

    float row1Y_;  
    float row2Y_;  

    HanoiBoardWidget board_;

    UIButton btnSolve_;
    UIButton btnPrev_;
    UIButton btnNext_;
    UIButton btnPlayStop_;
    UIButton btnDiskMinus_;
    UIButton btnDiskPlus_;
    UIButton btnSpeedMinus_;
    UIButton btnSpeedPlus_;

    UIList historyList_;

    const glm::vec4 COLOR_BG    = {0.15f, 0.15f, 0.18f, 1.f};
    const glm::vec4 COLOR_PANEL = {0.18f, 0.18f, 0.22f, 1.f};

public:
    std::function<void()> onSolve;
    std::function<void()> onPrev;
    std::function<void()> onNext;
    std::function<void()> onPlayStop;
    std::function<void()> onSpeedUp;
    std::function<void()> onSpeedDown;
    std::function<void()> onDiskPlus;
    std::function<void()> onDiskMinus;

    HanoiView(HanoiModel& m, float x, float y, float w, float h)
        : model_(m), x_(x), y_(y), w_(w), h_(h)
        , boardH_(h * BOARD_RATIO)
        , panelH_(h * (1.f - BOARD_RATIO))
        , panelBottom_(y)
        , panelTop_(y + panelH_)
        , row2Y_(y + pad_ + btnH_ * 0.5f)
        , row1Y_(y + pad_ * 2.f + btnH_ * 1.5f)

        , board_(x + w / 2.f, y + panelH_ + boardH_ / 2.f, w, boardH_, m)
 
        , btnSolve_   (x + pad_ + btnW_ / 2.f,                              row1Y_, btnW_,      btnH_, {0.25f,0.55f,0.25f,1.f}, "Решить",  {1,1,1})
        , btnPrev_    (x + pad_*2 + btnW_ + smallBtnW_/2.f,                 row1Y_, smallBtnW_, btnH_, {0.25f,0.35f,0.65f,1.f}, "◀",       {1,1,1})
        , btnNext_    (x + pad_*3 + btnW_ + smallBtnW_*1.5f,                row1Y_, smallBtnW_, btnH_, {0.25f,0.35f,0.65f,1.f}, "▶",       {1,1,1})
        , btnPlayStop_(x + pad_*4 + btnW_ + smallBtnW_*2.f + btnW_/2.f,     row1Y_, btnW_,      btnH_, {0.45f,0.25f,0.65f,1.f}, "▶ Авто",  {1,1,1})

        , btnDiskMinus_ (x + pad_ + smallBtnW_/2.f,                         row2Y_, smallBtnW_, btnH_, {0.35f,0.35f,0.35f,1.f}, "-",       {1,1,1})
        , btnDiskPlus_  (x + pad_*2 + smallBtnW_*1.5f + 60.f,               row2Y_, smallBtnW_, btnH_, {0.35f,0.35f,0.35f,1.f}, "+",       {1,1,1})

        , btnSpeedMinus_(x + pad_*4 + smallBtnW_*2.f + 60.f + btnW_*0.5f,   row2Y_, smallBtnW_, btnH_, {0.35f,0.35f,0.35f,1.f}, "-",       {1,1,1})
        , btnSpeedPlus_ (x + pad_*5 + smallBtnW_*3.f + 60.f + btnW_*0.5f + 80.f, row2Y_, smallBtnW_, btnH_, {0.35f,0.35f,0.35f,1.f}, "+", {1,1,1})

        , historyList_(
            x + w / 2.f,
            y + pad_*3 + btnH_*2.f + (panelH_ - pad_*4 - btnH_*2.f) / 2.f,
            w - pad_*2.f,
            panelH_ - pad_*4.f - btnH_*2.f)
    {
        historyList_.setShowScrollbar(true);
    }

    void onEvent(EventSystem& events) {
        btnSolve_    .onEvent(events);
        btnPrev_     .onEvent(events);
        btnNext_     .onEvent(events);
        btnPlayStop_ .onEvent(events);
        btnDiskMinus_.onEvent(events);
        btnDiskPlus_ .onEvent(events);
        btnSpeedMinus_.onEvent(events);
        btnSpeedPlus_ .onEvent(events);
        historyList_ .onEvent(events);

        if (btnSolve_   .isPressed && onSolve)    onSolve();
        if (btnPrev_    .isPressed && onPrev)      onPrev();
        if (btnNext_    .isPressed && onNext)      onNext();
        if (btnPlayStop_.isPressed && onPlayStop) {
            onPlayStop();
            btnPlayStop_.setText(model_.autoPlaying ? "⏹ Стоп" : "▶ Авто");
        }
        if (btnDiskMinus_.isPressed && onDiskMinus) onDiskMinus();
        if (btnDiskPlus_ .isPressed && onDiskPlus)  onDiskPlus();
        if (btnSpeedMinus_.isPressed && onSpeedDown) onSpeedDown();
        if (btnSpeedPlus_ .isPressed && onSpeedUp)   onSpeedUp();
    }

    void draw(Renderer& r, TextRenderer& tr) {
        r.begin();
        tr.begin();

        r.draw({x_, y_}, {w_, h_}, COLOR_BG);
        r.draw({x_, panelBottom_}, {w_, panelH_}, COLOR_PANEL);

        tr.drawText("Ханойские башни",
                    x_ + w_ / 2.f - 80.f,
                    y_ + h_ - 22.f, 1.f, {0.9f,0.9f,0.9f});

        if (model_.solved) {
            std::string info = std::format("Шаг {}/{}", model_.currentStep, model_.totalSteps());
            tr.drawText(info, x_ + w_ - 160.f, y_ + h_ - 22.f, 1.f, {0.7f,0.9f,0.7f});
        }

        btnSolve_    .draw(r, tr);
        btnPrev_     .draw(r, tr);
        btnNext_     .draw(r, tr);
        btnPlayStop_ .draw(r, tr);
        btnDiskMinus_.draw(r, tr);
        btnDiskPlus_ .draw(r, tr);
        btnSpeedMinus_.draw(r, tr);
        btnSpeedPlus_ .draw(r, tr);

        {
            float lx = x_ + pad_*2 + smallBtnW_ + 4.f;
            float ly = row2Y_ - tr.getLineHeight()/2.f + tr.getAscent();
            tr.drawText(std::format("Диски: {}", model_.diskCount), lx, ly, 1.f, {0.85f,0.85f,0.85f});
        }

        {
            float lx = x_ + pad_*4 + smallBtnW_*2.f + 60.f + btnW_*0.5f + smallBtnW_ + 4.f;
            float ly = row2Y_ - tr.getLineHeight()/2.f + tr.getAscent();
            tr.drawText(std::format("Скорость: {:.1f}", model_.autoSpeed), lx, ly, 1.f, {0.85f,0.85f,0.85f});
        }

        r.end();
        tr.end();

        historyList_.draw(r, tr);
        board_.draw(r, tr);
    }

    void update(float dt) {
        btnSolve_    .update(dt);
        btnPrev_     .update(dt);
        btnNext_     .update(dt);
        btnPlayStop_ .update(dt);
        btnDiskMinus_.update(dt);
        btnDiskPlus_ .update(dt);
        btnSpeedMinus_.update(dt);
        btnSpeedPlus_ .update(dt);
    }

    void setPlayButtonText(const std::string& t) { btnPlayStop_.setText(t); }
    void refreshHistory() {
        historyList_.clearItems();
        const auto& hist = model_.hanoi.history();
        for (size_t i = 0; i < hist.getLength(); ++i) {
            const Move& mv = hist.get(i);
            historyList_.addItem(std::format("{}  {}→{}  диск {}", i+1, mv.from, mv.to, mv.disk));
        }
    }
    void refreshDiskCount() {}
    void refreshSpeed()     {}
};
