/**
 * Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later
 */

#include "DistrhoUI.hpp"
#if defined(DISTRHO_OS_WASM) && !defined(DISTRHO_PLUGIN_TARGET_CLAP)
#include "DistrhoStandaloneUtils.hpp"
#endif
#include "DearImGui/imgui_internal.h"
#include "ResizeHandle.hpp"
#include "veramobd.hpp"
#include "wstdcolors.hpp"

#include <deque>
#include <functional>

START_NAMESPACE_DISTRHO

// --------------------------------------------------------------------------------------------------------------------
class ImGuiPluginUI : public UI
{

    float ffldr = 1.0f;
    bool flmtr = 1.0f != 0.0f;
    float fmix = 50.0f;

    // ----------------------------------------------------------------------------------------------------------------

public:
   /**
      UI class constructor.
      The UI should be initialized to a default state that matches the plugin side.
    */
    ImGuiPluginUI()
        : UI(DISTRHO_UI_DEFAULT_WIDTH, DISTRHO_UI_DEFAULT_HEIGHT)
    {
        ImGuiIO& io(ImGui::GetIO());

        ImFontConfig fc;
        fc.FontDataOwnedByAtlas = true;
        fc.OversampleH = 1;
        fc.OversampleV = 1;
        fc.PixelSnapH = true;

        io.Fonts->AddFontFromMemoryCompressedTTF((void*)veramobd_compressed_data, veramobd_compressed_size, 16.0f * getScaleFactor(), &fc);
        io.Fonts->AddFontFromMemoryCompressedTTF((void*)veramobd_compressed_data, veramobd_compressed_size, 21.0f * getScaleFactor(), &fc);
        io.Fonts->AddFontFromMemoryCompressedTTF((void*)veramobd_compressed_data, veramobd_compressed_size, 12.5f * getScaleFactor(), &fc);
        io.Fonts->Build();
        io.FontDefault = io.Fonts->Fonts[1];
    }

protected:
    // ----------------------------------------------------------------------------------------------------------------
    // DSP/Plugin Callbacks

   /**
      A parameter has changed on the plugin side.@n
      This is called by the host to inform the UI about parameter changes.
    */
    void parameterChanged(uint32_t index, float value) override
    {
        switch (index) {
            case 0:
                ffldr = value;
                break;
            case 1:
                flmtr = value != 0.0f;
                break;
            case 2:
                fmix = value;
                break;

            default: return;
        }

        repaint();
    }

    // ----------------------------------------------------------------------------------------------------------------
    // Widget Callbacks


   /**
      ImGui specific onDisplay function.
    */
    void onImGuiDisplay() override
    {
        sendHeld();

        const float width = getWidth();
        const float height = getHeight();
        const float margin = 0.0f;
        auto scaleFactor = getScaleFactor();
        #if defined(DISTRHO_OS_WASM) && !defined(DISTRHO_PLUGIN_TARGET_CLAP)
        static bool inputActive = false;
        #endif

        ImGui::SetNextWindowPos(ImVec2(margin, margin));
        ImGui::SetNextWindowSize(ImVec2(width - 2 * margin, height - 2 * margin));

        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
        style.ChildBorderSize = 1.0f * scaleFactor;

        style.Colors[ImGuiCol_TitleBgActive] = (ImVec4)WstdTitleBgActive;
        style.Colors[ImGuiCol_WindowBg] = (ImVec4)WstdWindowBg;

        ImGuiIO& io(ImGui::GetIO());
        ImFont* defaultFont = ImGui::GetFont();
        ImFont* titleBarFont = io.Fonts->Fonts[2];
        ImFont* mediumFont = io.Fonts->Fonts[3];

        auto intense         = (ffldr * 7.5f - 20.0f) / 5.0f;
        auto FldrActive      = ColorBright(Red, intense);
        auto FldrHovered     = ColorBright(RedBr, intense);
        auto SyncSw          = ColorBright(WhiteDr, intense);
        auto SyncGr          = ColorBright(Grey, intense);
        auto SyncGrHovered   = ColorBright(GreyBr, intense);
        auto SyncAct         = ColorBright(GreenDr, intense);
        auto SyncActHovered  = ColorBright(Green, intense);
        auto MixActive       = ColorMix(Green, Yellow, intense, fmix);
        auto MixHovered      = ColorMix(GreenBr, YellowBr, intense, fmix);

        const float hundred = 100 * scaleFactor;
        const float toggleWidth = 20 * scaleFactor;
        const float comboWidth = 42 * scaleFactor;

        auto elevstep = 0.1f;
        auto percstep = 1.0f;

        if (io.KeyShift)
        {
            elevstep = 0.01f;
            percstep = 0.1f;
        }

        // The mouse moves in pixels of the screen: the same way on it is the same change at every scale factor
        const float pixels = getScaleFactor();
        io.MouseDragThreshold = 6.0f * pixels;
        io.MouseDoubleClickMaxDist = 6.0f * pixels;
        if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
        {
            elevstep /= pixels;
            percstep /= pixels;
        }

        ImGui::PushFont(titleBarFont);
        if (ImGui::Begin("WSTD FLDR", nullptr, ImGuiWindowFlags_NoResize + ImGuiWindowFlags_NoCollapse + ImGuiWindowFlags_NoScrollbar))
        {
            ImGui::Dummy(ImVec2(0.0f, 6.0f * scaleFactor));
            ImGui::PushFont(defaultFont);

            #if defined(DISTRHO_OS_WASM) && !defined(DISTRHO_PLUGIN_TARGET_CLAP)
            if (!inputActive)
            {
                ImGui::OpenPopup("Activate");
            }

            if (ImGui::BeginPopupModal("Activate", nullptr, ImGuiWindowFlags_NoResize + ImGuiWindowFlags_NoMove))
            {
                if (ImGui::Button("OK", ImVec2(80, 0)))
                {
                    requestAudioInput();
                    inputActive = true;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
            #endif

            auto ImGuiKnob_Flags = ImGuiKnobFlags_DoubleClickReset + ImGuiKnobFlags_ValueTooltip + ImGuiKnobFlags_NoInput + ImGuiKnobFlags_ValueTooltipHideOnClick;
            auto ImGuiKnob_FlagsLog = ImGuiKnob_Flags + ImGuiKnobFlags_Logarithmic;


            ImGui::PushStyleColor(ImGuiCol_ButtonActive,    (ImVec4)FldrActive);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered,   (ImVec4)FldrHovered);
            if (ImGuiKnobs::Knob(
                "Fldr", &ffldr, 1.0f, 13.37f, elevstep, "%.2f",
                ImGuiKnobVariant_SteppedTick, hundred, ImGuiKnob_Flags, 11))
            {
                if (ImGui::IsItemActivated())
                {
                    editParameter(0, true);
                    if (ImGui::IsMouseDoubleClicked(0))
                        ffldr = 1.0f;
                }
                setParameterValue(0, ffldr);
            }
            else if (ImGui::IsItemActivated())
                editParameter(0, true);
            if (ImGui::IsItemDeactivated())
                editParameter(0, false);
            ImGui::PopStyleColor(2);
            ImGui::SameLine();

            ImGui::BeginGroup();
            {
                // Title text
                ImGui::PushStyleColor(ImGuiCol_Text, TextClr);
                CenterTextX("Lmtr", toggleWidth);
                ImGui::PopStyleColor();

                ImGui::Dummy(ImVec2(0.0f, 35.0f) * scaleFactor);

                // knob
                ImGui::PushStyleColor(ImGuiCol_Text,            (ImVec4)SyncSw);

                // inactive colors
                ImGui::PushStyleColor(ImGuiCol_FrameBg,         (ImVec4)SyncGr);
                ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,  (ImVec4)SyncGrHovered);

                // active colors
                ImGui::PushStyleColor(ImGuiCol_Button,          (ImVec4)SyncAct);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered,   (ImVec4)SyncActHovered);
                if (ImGui::Toggle("##Lmtr", &flmtr, ImGuiToggleFlags_Animated))
                {
                    if (ImGui::IsItemActivated())
                    {
                        editParameter(1, true);
                        setParameterValue(1, flmtr);
                    }
                }
                if (ImGui::IsItemDeactivated())
                    editParameter(1, false);
                ImGui::PopStyleColor(5);
            }
            ImGui::EndGroup();
            ImGui::SameLine();

            ImGui::PushStyleColor(ImGuiCol_ButtonActive,    (ImVec4)MixActive);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered,   (ImVec4)MixHovered);
            if (ImGuiKnobs::Knob(
                "Mix", &fmix, 0.0f, 100.0f, percstep, "%.1f%%", ImGuiKnobVariant_SteppedTick, hundred, ImGuiKnob_Flags, 11))
            {
                if (ImGui::IsItemActivated())
                {
                    editParameter(2, true);
                    if (ImGui::IsMouseDoubleClicked(0))
                        fmix = 50.0f;
                }
                setParameterValue(2, fmix);
            }
            else if (ImGui::IsItemActivated())
                editParameter(2, true);
            if (ImGui::IsItemDeactivated())
                editParameter(2, false);
            ImGui::PopStyleColor(2);


            ImGui::PopFont();
        }
        ImGui::PopFont();
        ImGui::End();
    }

   /**
      ImGui drops a movement that comes in the same frame as the release after it, and with it the whole of a very quick drag.
      So a release waits until ImGui has seen all before it, and what comes after the release waits behind it.
    */
    bool onMouse(const MouseEvent& event) override
    {
        if (held.empty() && event.press)
            return UI::onMouse(event);
        if (! event.press)
        {
            // A browser may tell the last movement only after the release, which has the position, too
            MotionEvent last;
            last.mod = event.mod;
            last.flags = event.flags;
            last.time = event.time;
            last.pos = event.pos;
            last.absolutePos = event.absolutePos;
            onMotion(last);
        }
        held.push_back({! event.press, [this, event] { UI::onMouse(event); }});
        return true;
    }

    bool onMotion(const MotionEvent& event) override
    {
        if (held.empty())
            return UI::onMotion(event);
        held.push_back({false, [this, event] { UI::onMotion(event); }});
        return false;
    }

    bool onScroll(const ScrollEvent& event) override
    {
        if (held.empty())
            return UI::onScroll(event);
        held.push_back({false, [this, event] { UI::onScroll(event); }});
        return true;
    }

    bool onKeyboard(const KeyboardEvent& event) override
    {
        if (held.empty())
            return UI::onKeyboard(event);
        held.push_back({false, [this, event] { UI::onKeyboard(event); }});
        return false;
    }

   /**
      Once per frame: the oldest release and what came after it, up to the next release.
    */
    void sendHeld()
    {
        if (held.empty() || ! ImGui::GetCurrentContext()->InputEventsQueue.empty())
            return;
        do
        {
            held.front().send();
            held.pop_front();
        } while (! held.empty() && ! held.front().isRelease);
    }

    struct HeldEvent
    {
        bool isRelease;
        std::function<void()> send;
    };
    std::deque<HeldEvent> held;

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ImGuiPluginUI)
};

// --------------------------------------------------------------------------------------------------------------------

UI* createUI()
{
    return new ImGuiPluginUI();
}

// --------------------------------------------------------------------------------------------------------------------

END_NAMESPACE_DISTRHO
