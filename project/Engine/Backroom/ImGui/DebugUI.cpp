#include "DebugUI.h"

#ifndef NDEBUG
#include "GameTime.h"
#include "externals/imgui/imgui.h"
#include "externals/imgui/imgui_internal.h"
#include <algorithm>

namespace {
    bool visible = true;
    bool restoring = false;
    constexpr ImVec4 accent{ 0.36f, 0.86f, 0.81f, 1.0f };

    bool DrawToolbar(GameTime& time) {
        if (!ImGui::BeginMainMenuBar()) return false;
        const float width = ImGui::GetWindowWidth();
        const float fps = ImGui::GetIO().Framerate;
        const ImVec4 color = fps >= 50 ? accent : fps >= 30
            ? ImVec4{ 1.0f, 0.79f, 0.38f, 1.0f } : ImVec4{ 1.0f, 0.48f, 0.45f, 1.0f };

        if (width >= 880) {
            ImGui::TextColored(accent, "  ACTION ENGINE ");
            ImGui::Separator();
        }
        ImGui::TextColored(color, "%5.1f FPS", fps);
        if (width >= 600) ImGui::TextDisabled("%5.2f ms", fps > 0 ? 1000.0f / fps : 0.0f);
        ImGui::Separator();
        if (width >= 510) ImGui::TextUnformatted("時間倍率");
        float scale = time.GetTimeScale();
        ImGui::SetNextItemWidth(80.0f);
        if (ImGui::DragFloat("##TimeScale", &scale, 0.01f, 0.0f, 10.0f, "%.2f x", ImGuiSliderFlags_AlwaysClamp)) {
            time.SetTimeScale(scale);
        }
        if (ImGui::SmallButton("1x")) time.SetTimeScale(1.0f);

        const char* shortcuts = width >= 900 ? "F2  UI切替    F3  プレイヤー    F4  編集    F11  マウス" : "F2  UI切替";
        const char* resetLabel = "配置リセット";
        const float resetWidth = ImGui::CalcTextSize(resetLabel).x + 2 * ImGui::GetStyle().FramePadding.x;
        const float hintWidth = ImGui::CalcTextSize(shortcuts).x + 18.0f;
        const float resetX = width - resetWidth - 10.0f;
        if (ImGui::GetCursorPosX() + hintWidth < resetX) {
            ImGui::SetCursorPosX(resetX - hintWidth);
            ImGui::TextDisabled("%s", shortcuts);
        }
        if (ImGui::GetCursorPosX() < resetX) ImGui::SetCursorPosX(resetX);
        const bool reset = ImGui::SmallButton(resetLabel);
        ImGui::EndMainMenuBar();
        return reset;
    }

    void BuildLayout(ImGuiID root, const ImGuiViewport& viewport) {
        ImGui::DockBuilderRemoveNode(root);
        ImGui::DockBuilderAddNode(root, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodePos(root, viewport.WorkPos);
        ImGui::DockBuilderSetNodeSize(root, viewport.WorkSize);

        // 初期配置だけを指定し、以降はユーザーが調整したドッキングを優先する。
        const float width = viewport.WorkSize.x;
        const float sidebar = (std::min)(std::clamp(width * 0.28f, 352.0f, 420.0f), width * 0.48f);
        ImGuiID right, upper, lower;
        ImGui::DockBuilderSplitNode(root, ImGuiDir_Right, sidebar / width, &right, nullptr);
        ImGui::DockBuilderSplitNode(right, ImGuiDir_Up, 0.45f, &upper, &lower);
        for (const char* name : { DebugUI::Camera, DebugUI::Sky, DebugUI::Fade, DebugUI::Audio, DebugUI::EditorList }) {
            ImGui::DockBuilderDockWindow(name, upper);
        }
        for (const char* name : { DebugUI::Effects, DebugUI::Traps, DebugUI::Player, DebugUI::Collision, DebugUI::Inspector }) {
            ImGui::DockBuilderDockWindow(name, lower);
        }
        ImGui::DockBuilderFinish(root);
    }
}

namespace DebugUI {
    void ApplyStyle() {
        ImGui::StyleColorsDark();
        auto& style = ImGui::GetStyle();
        style.WindowPadding = { 12, 10 };
        style.FramePadding = { 7, 5 };
        style.ItemSpacing = { 9, 6 };
        style.ItemInnerSpacing = { 7, 4 };
        style.IndentSpacing = 15;
        style.ScrollbarSize = 11;
        style.FrameRounding = 3;
        style.GrabRounding = 3;
        style.TabRounding = 4;
        style.DockingSeparatorSize = 3;
        auto* colors = style.Colors;
        colors[ImGuiCol_WindowBg] = { 0.065f, 0.083f, 0.11f, 0.96f };
        colors[ImGuiCol_MenuBarBg] = colors[ImGuiCol_TitleBg] = { 0.052f, 0.068f, 0.094f, 1 };
        colors[ImGuiCol_TitleBgActive] = colors[ImGuiCol_TitleBg];
        colors[ImGuiCol_Text] = { 0.90f, 0.93f, 0.97f, 1 };
        colors[ImGuiCol_TextDisabled] = { 0.62f, 0.69f, 0.76f, 1 };
        colors[ImGuiCol_Separator] = colors[ImGuiCol_Border] = { 0.18f, 0.23f, 0.29f, 1 };
        colors[ImGuiCol_FrameBg] = { 0.125f, 0.16f, 0.205f, 1 };
        colors[ImGuiCol_TabDimmed] = colors[ImGuiCol_Tab] = { 0.10f, 0.13f, 0.17f, 1 };
        colors[ImGuiCol_Button] = colors[ImGuiCol_Header] = { 0.15f, 0.21f, 0.27f, 1 };
        colors[ImGuiCol_TabSelected] = colors[ImGuiCol_TabDimmedSelected] = { 0.12f, 0.28f, 0.31f, 1 };
        colors[ImGuiCol_TabSelectedOverline] = colors[ImGuiCol_TabDimmedSelectedOverline] = accent;
        colors[ImGuiCol_CheckMark] = colors[ImGuiCol_SliderGrabActive] = accent;
        colors[ImGuiCol_SliderGrab] = { 0.23f, 0.63f, 0.61f, 1 };
        colors[ImGuiCol_FrameBgHovered] = colors[ImGuiCol_ButtonHovered] =
            colors[ImGuiCol_HeaderHovered] = colors[ImGuiCol_TabHovered] = { 0.17f, 0.35f, 0.39f, 1 };
        colors[ImGuiCol_FrameBgActive] = colors[ImGuiCol_ButtonActive] =
            colors[ImGuiCol_HeaderActive] = { 0.14f, 0.42f, 0.43f, 1 };
    }

    void DrawLayout(GameTime& time) {
        restoring = false;
        if (ImGui::IsKeyPressed(ImGuiKey_F2, false)) {
            visible = !visible;
            restoring = visible;
        }
        const ImGuiID root = ImHashStr("ActionEngine.DebugDock.v1");
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        const bool reset = visible && DrawToolbar(time);
        if (visible && viewport->WorkSize.x > 0 && viewport->WorkSize.y > 0 &&
            (reset || !ImGui::DockBuilderGetNode(root))) {
            BuildLayout(root, *viewport);
        }

        ImGuiDockNodeFlags flags = ImGuiDockNodeFlags_PassthruCentralNode;
        if (!visible) flags |= ImGuiDockNodeFlags_KeepAliveOnly;
        ImGui::DockSpaceOverViewport(root, viewport, flags);
    }

    bool IsVisible() { return visible; }
    void Show() { visible = true; }

    Panel::Panel(const char* title, const char* neighbor, bool focus) {
        if (!visible) return;
        if (neighbor) {
            // すでに保存された旧レイアウトにも初回だけ追加し、手動配置は維持する。
            const auto* anchor = ImGui::FindWindowByName(neighbor);
            if (anchor && anchor->DockId) ImGui::SetNextWindowDockID(anchor->DockId, ImGuiCond_FirstUseEver);
        }
        if (focus) ImGui::SetNextWindowFocus();
        if (restoring) {
            // 再表示時は、隠す前に選択されていたタブを優先する。
            const auto* window = ImGui::FindWindowByName(title);
            if (window && window->DockTabIsVisible) ImGui::SetNextWindowFocus();
        }
        m_open = true;
        m_draw = ImGui::Begin(title, nullptr, ImGuiWindowFlags_NoFocusOnAppearing);
        if (focus) {
            // キーボードのフォーカスは最後のウィンドウに移るため、各ドックでも表示タブを指定する。
            auto* window = ImGui::GetCurrentWindowRead();
            if (window->DockNode && window->DockNode->TabBar) {
                window->DockNode->TabBar->NextSelectedTabId = window->TabId;
            }
        }
        if (m_draw) ImGui::PushItemWidth(-108.0f);
    }

    Panel::~Panel() {
        if (m_draw) ImGui::PopItemWidth();
        if (m_open) ImGui::End();
    }
}
#endif
