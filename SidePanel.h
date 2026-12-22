#pragma once

// Fixed HP/MP bars on the right side of the console.
// The log keeps flowing on the left; the bars are redrawn at the
// same screen position, so they do not scroll away.
//
// Usage:
//   1. Call EnableSidePanel(); once at the start of main.
//   2. Call DrawSidePanel(battle, output); after printing log lines
//      and before waiting for input. Each call redraws the bars.
//   3. Make the console at least 120 columns wide
//      (about 80 for the log + about 38 for the bars).
//      Log lines longer than 80 columns will overlap the bars.
//
// Note: console only. If output is redirected to a file, the
// escape sequences are written as-is.

#include <algorithm>
#include <map>
#include <ostream>
#include <string>

#include "Battle.h"
#include "GameModel.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Enable ANSI escape sequences on the Windows console.
inline void EnableSidePanel()
{
#ifdef _WIN32
    const HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (handle != INVALID_HANDLE_VALUE && GetConsoleMode(handle, &mode))
    {
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

// Clear the whole console and move the cursor to the top left.
// Call this before redrawing a screen (shop, formation, ...)
// so old log lines do not pile up.
inline void ClearScreen(std::ostream& output)
{
    output << "\x1b[2J\x1b[H";
    output.flush();
}

namespace side_panel_detail
{
    // Left column of the panel (1-based). Keep log lines left of this.
    constexpr int PanelColumn = 82;
    // Panel width per line (for clearing).
    constexpr int PanelWidth = 38;
    // Bar length in characters.
    constexpr int BarWidth = 16;

    inline std::string MakeBar(int value, int maxValue)
    {
        int filled = (maxValue > 0) ? value * BarWidth / maxValue : 0;
        filled = (std::max)(0, (std::min)(BarWidth, filled));
        std::string bar;
        for (int i = 0; i < BarWidth; ++i)
        {
            bar += (i < filled) ? "#" : "-";
        }
        return bar;
    }

    // Write text at the panel position on the given row,
    // clearing that panel line first.
    inline void WritePanelLine(std::ostream& output, int row,
        const std::string& text)
    {
        output << "\x1b[" << row << ";" << PanelColumn << "H"
            << std::string(PanelWidth, ' ')
            << "\x1b[" << row << ";" << PanelColumn << "H"
            << text;
    }
} // namespace side_panel_detail

// Draw name / HP bar / MP bar for every fighter at the top right.
// The cursor position is saved and restored, so the log continues
// from where it was.
inline void DrawSidePanel(const Battle& battle, std::ostream& output)
{
    using namespace side_panel_detail;

    output << "\x1b[s"; // save cursor

    int row = 1;
    WritePanelLine(output, row++, "=== PARTY ===");

    for (const Battle::FighterState& fighter : battle.GetFighters())
    {
        const Player& player = *fighter.player;

        WritePanelLine(output, row++,
            player.GetName() +
            (player.IsDead() ? "  [DOWN]" : ""));

        const int hp = player.GetHp();
        const int maxHp = player.GetMaxHp();
        const char* hpColor = "\x1b[32m"; // green
        if (maxHp > 0 && hp * 4 <= maxHp)
        {
            hpColor = "\x1b[31m"; // red (1/4 or less)
        }
        else if (maxHp > 0 && hp * 2 <= maxHp)
        {
            hpColor = "\x1b[33m"; // yellow (half or less)
        }
        WritePanelLine(output, row++,
            std::string("HP ") + hpColor +
            MakeBar(hp, maxHp) + "\x1b[0m " +
            std::to_string(hp) + "/" + std::to_string(maxHp));

        WritePanelLine(output, row++,
            std::string("MP \x1b[36m") +
            MakeBar(player.GetMp(), player.GetMaxMp()) +
            "\x1b[0m " +
            std::to_string(player.GetMp()) + "/" +
            std::to_string(player.GetMaxMp()));

        WritePanelLine(output, row++, ""); // blank line
    }

    // Enemy HP below the party.
    const Enemy& enemy = battle.GetEnemy();
    WritePanelLine(output, row++, "=== ENEMY ===");
    WritePanelLine(output, row++, enemy.GetName());
    WritePanelLine(output, row++,
        std::string("HP \x1b[31m") +
        MakeBar(enemy.GetHP(), enemy.GetMaxHP()) +
        "\x1b[0m " +
        std::to_string(enemy.GetHP()) + "/" +
        std::to_string(enemy.GetMaxHP()));
    if (enemy.GetField() > 0)
    {
        WritePanelLine(output, row++,
            "Field " + std::to_string(enemy.GetField()));
    }

    output << "\x1b[u"; // restore cursor
    output.flush();
}

// Draw owned characters (party + bench) at the top right:
// total counts, then each character aggregated by name and star
// with how many copies are owned. For the shop / formation screens.
// Call it after drawing the shop screen; the cursor is restored,
// so the input prompt stays where it was.
inline void DrawOwnedPanel(const GameModel& model, std::ostream& output)
{
    using namespace side_panel_detail;

    const Party::PlayerList& party = model.GetParty().GetMembers();
    const Party::PlayerList& bench = model.GetBench().GetMembers();

    // Aggregate copies by (name, star).
    std::map<std::pair<std::string, int>, int> owned;
    for (const auto& player : party)
    {
        ++owned[{player->GetName(), player->GetStar()}];
    }
    for (const auto& player : bench)
    {
        ++owned[{player->GetName(), player->GetStar()}];
    }

    output << "\x1b[s"; // save cursor

    int row = 1;
    WritePanelLine(output, row++, "=== OWNED ===");
    WritePanelLine(output, row++,
        "Party " + std::to_string(party.size()) +
        " / Bench " + std::to_string(bench.size()));
    WritePanelLine(output, row++, "");

    for (const auto& entry : owned)
    {
        const std::string& name = entry.first.first;
        const int star = entry.first.second;
        const int count = entry.second;
        WritePanelLine(output, row++,
            name + "  Star" + std::to_string(star) +
            "  x" + std::to_string(count));
    }
    if (owned.empty())
    {
        WritePanelLine(output, row++, "(none)");
    }

    output << "\x1b[u"; // restore cursor
    output.flush();
}
