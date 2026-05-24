#pragma once
#include "HanoiModel.hpp"
#include "UI.hpp"



class HanoiBoardWidget : public UIWidget {
    const HanoiModel& model_;

    static constexpr int MAX_DISKS = 12;
    static const glm::vec4 DISK_COLORS[MAX_DISKS];

    static constexpr float PEG_WIDTH      = 8.f;
    static constexpr float DISK_HEIGHT    = 18.f;
    static constexpr float DISK_MIN_WIDTH = 30.f;
    static constexpr float BASE_HEIGHT    = 12.f;

public:
    HanoiBoardWidget(float x, float y, float w, float h, const HanoiModel& model)
        : UIWidget(x, y, w, h), model_(model) {}

    void update(float) override {}

    void draw(Renderer& r, TextRenderer& tr) override {
        if (!isVisible) return;

        float left   = centerX - width  / 2.f;
        float bottom = centerY - height / 2.f;
        float top    = centerY + height / 2.f;


        r.draw({left, bottom}, {width, height}, {0.10f, 0.10f, 0.14f, 1.f});


        r.draw({left, bottom}, {(float)width, BASE_HEIGHT}, {0.35f, 0.25f, 0.15f, 1.f});

        int n = model_.diskCount;
        
        float sectionW  = width / 3.f;
        float diskMaxW  = sectionW - 20.f;

        for (int peg = 0; peg < 3; ++peg) {
            float pegCX = left + sectionW * peg + sectionW / 2.f;
            float pegH  = top - bottom - BASE_HEIGHT;


            r.draw({pegCX - PEG_WIDTH / 2.f, bottom + BASE_HEIGHT},
                   {PEG_WIDTH, pegH},
                   {0.55f, 0.45f, 0.30f, 1.f});

            if (!model_.solved) continue;

            const ArraySequence<int>& disks = model_.currentSnapshot().pegs[peg];

            for (size_t d = 0; d < disks.getLength(); ++d) {
                int diskId = disks.get(d);

                float t = (n <= 1) ? 1.f : static_cast<float>(diskId) / (n - 1);
                float dw = DISK_MIN_WIDTH + t * (diskMaxW - DISK_MIN_WIDTH);
                float dh = DISK_HEIGHT;
                float dy = bottom + BASE_HEIGHT + d * (dh + 2.f);
                float dx = pegCX - dw / 2.f;

                glm::vec4 color = DISK_COLORS[diskId % MAX_DISKS];

                r.draw({dx, dy}, {dw, dh}, color);

                
                if (dw > 24.f) {
                    std::string label = std::to_string(diskId);
                    float textX = pegCX - tr.getTextWidth(label) / 2.f;
                    float textY = dy + dh * 0.15f;
                    tr.drawText(label, textX, textY, 0.8f, {0.f, 0.f, 0.f});
                }
            }
        }

        r.end();
        tr.textFlush();
    }
};

inline const glm::vec4 HanoiBoardWidget::DISK_COLORS[HanoiBoardWidget::MAX_DISKS] = {
    {0.95f, 0.30f, 0.30f, 1.f},  // 0  красный
    {0.95f, 0.60f, 0.10f, 1.f},  // 1  оранжевый
    {0.95f, 0.90f, 0.10f, 1.f},  // 2  жёлтый
    {0.30f, 0.85f, 0.30f, 1.f},  // 3  зелёный
    {0.10f, 0.75f, 0.85f, 1.f},  // 4  голубой
    {0.20f, 0.40f, 0.90f, 1.f},  // 5  синий
    {0.60f, 0.20f, 0.90f, 1.f},  // 6  фиолетовый
    {0.90f, 0.20f, 0.70f, 1.f},  // 7  розовый
    {0.40f, 0.90f, 0.60f, 1.f},  // 8  мятный
    {0.90f, 0.50f, 0.20f, 1.f},  // 9  тёмно-оранжевый
    {0.20f, 0.80f, 0.80f, 1.f},  // 10 бирюзовый
    {0.80f, 0.80f, 0.20f, 1.f},  // 11 оливковый
};