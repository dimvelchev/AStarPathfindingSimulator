
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

#include "Grid.h"
#include "Position.h"
#include "AStar.h"

enum class EditMode
{
    Wall,
    Start,
    Goal
};

enum class AnimationPhase
{
    Idle,
    Exploring,
    DrawingPath,
    Finished
};

int main()
{
    const int rows = 20;
    const int cols = 25;

    const float cellSize = 26.0f;
    const float offsetX = 35.0f;
    const float offsetY = 105.0f;

    Grid grid(rows, cols);

    Position start{ 2, 2 };
    Position goal{ 16, 22 };

    for (int row = 5; row <= 8; row++)
    {
        grid.setCell(row, 6, CellType::Wall);
    }

    AStar astar;
    HeuristicType heuristic = HeuristicType::Octile;
    EditMode mode = EditMode::Wall;
    AnimationPhase phase = AnimationPhase::Idle;

    SearchResult result;

    std::vector<std::vector<bool>> visibleExplored(
        rows, std::vector<bool>(cols, false)
    );

    std::vector<std::vector<bool>> visiblePath(
        rows, std::vector<bool>(cols, false)
    );

    bool searched = false;
    bool paused = false;
    bool drawingWalls = false;
    bool erasingWalls = false;

    size_t exploredStep = 0;
    size_t pathStep = 0;

    double pathCost = 0.0;
    double searchTime = 0.0;

    sf::Clock animationClock;

    sf::RenderWindow window(
        sf::VideoMode({ 1130, 900 }),
        "A* Pathfinding Simulator"
    );

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/segoeui.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cerr << "Could not load font!\n";
        return 1;
    }

    // Colors
    const sf::Color background(18, 24, 35);
    const sf::Color panelColor(25, 34, 49);
    const sf::Color buttonColor(39, 51, 69);
    const sf::Color borderColor(55, 70, 91);

    const sf::Color accent(35, 205, 185);
    const sf::Color white(235, 241, 247);
    const sf::Color muted(153, 170, 190);

    const sf::Color startColor(35, 205, 145);
    const sf::Color goalColor(255, 170, 60);
    const sf::Color exploredColor(37, 116, 174);
    const sf::Color currentColor(49, 201, 237);
    const sf::Color pathColor(255, 210, 65);

    const sf::Color successColor(41, 229, 151);
    const sf::Color errorColor(255, 110, 110);

    sf::RectangleShape cell(
        sf::Vector2f(cellSize - 2.0f, cellSize - 2.0f)
    );

    // Check whether a position is inside a rectangle
    auto contains = [&](sf::Vector2i mouse,
        float x, float y,
        float width, float height)
        {
            return mouse.x >= x &&
                mouse.x < x + width &&
                mouse.y >= y &&
                mouse.y < y + height;
        };

    // Draw rectangle
    auto drawRect = [&](float x, float y,
        float width, float height,
        sf::Color fill, sf::Color outline)
        {
            sf::RectangleShape rect(
                sf::Vector2f(width, height)
            );

            rect.setPosition(sf::Vector2f(x, y));
            rect.setFillColor(fill);
            rect.setOutlineColor(outline);
            rect.setOutlineThickness(1.0f);

            window.draw(rect);
        };

    // Draw text
    auto drawText = [&](const std::string& value,
        float x, float y,
        unsigned int size,
        sf::Color color,
        bool bold)
        {
            sf::Text text(font, value, size);

            text.setPosition(sf::Vector2f(x, y));
            text.setFillColor(color);

            if (bold)
            {
                text.setStyle(sf::Text::Bold);
            }

            window.draw(text);
        };

    // Draw right-aligned text
    auto drawRightText = [&](const std::string& value,
        float rightX, float y,
        unsigned int size,
        sf::Color color)
        {
            sf::Text text(font, value, size);

            text.setStyle(sf::Text::Bold);
            text.setFillColor(color);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setPosition(sf::Vector2f(
                rightX - bounds.size.x - bounds.position.x,
                y
            ));

            window.draw(text);
        };

    // Draw button
    auto drawButton = [&](const std::string& label,
        float x, float y,
        float width, float height,
        bool selected)
        {
            sf::Vector2i mouse =
                sf::Mouse::getPosition(window);

            bool hovered = contains(
                mouse, x, y, width, height
            );

            sf::Color fill = buttonColor;

            if (selected)
            {
                fill = accent;
            }
            else if (hovered)
            {
                fill = sf::Color(53, 70, 91);
            }

            drawRect(
                x, y, width, height,
                fill,
                selected ? accent : borderColor
            );

            drawText(
                label,
                x + 12.0f,
                y + (height - 20.0f) / 2.0f,
                14,
                selected ? background : white,
                selected
            );
        };

    // Format decimal values
    auto formatNumber = [&](double value)
        {
            std::ostringstream stream;

            stream << std::fixed
                << std::setprecision(2)
                << value;

            return stream.str();
        };

    // Get selected heuristic name
    auto getHeuristicName = [&]()
        {
            if (heuristic == HeuristicType::Manhattan)
            {
                return std::string("Manhattan");
            }

            if (heuristic == HeuristicType::Euclidean)
            {
                return std::string("Euclidean");
            }

            return std::string("Octile");
        };

    // Clear search and animation
    auto clearPath = [&]()
        {
            result = SearchResult{};

            searched = false;
            paused = false;
            phase = AnimationPhase::Idle;

            exploredStep = 0;
            pathStep = 0;

            pathCost = 0.0;
            searchTime = 0.0;

            for (auto& row : visibleExplored)
            {
                std::fill(row.begin(), row.end(), false);
            }

            for (auto& row : visiblePath)
            {
                std::fill(row.begin(), row.end(), false);
            }
        };

    // Replay the existing search
    auto replayAnimation = [&]()
        {
            if (!searched)
            {
                return;
            }

            exploredStep = 0;
            pathStep = 0;
            paused = false;

            for (auto& row : visibleExplored)
            {
                std::fill(row.begin(), row.end(), false);
            }

            for (auto& row : visiblePath)
            {
                std::fill(row.begin(), row.end(), false);
            }

            if (result.explored.empty())
            {
                phase = AnimationPhase::Finished;
            }
            else
            {
                phase = AnimationPhase::Exploring;
            }

            animationClock.restart();
        };

    // Execute A*
    auto runSearch = [&]()
        {
            clearPath();

            sf::Clock searchClock;

            result = astar.findPathWithSteps(
                grid, start, goal, heuristic
            );

            searchTime =
                searchClock.getElapsedTime().asSeconds() * 1000.0;

            searched = true;

            for (size_t i = 1; i < result.path.size(); i++)
            {
                bool diagonal =
                    result.path[i].row != result.path[i - 1].row &&
                    result.path[i].col != result.path[i - 1].col;

                pathCost += diagonal ? std::sqrt(2.0) : 1.0;
            }

            replayAnimation();
        };

    // Pause or resume
    auto togglePause = [&]()
        {
            if (phase == AnimationPhase::Exploring ||
                phase == AnimationPhase::DrawingPath)
            {
                paused = !paused;
                animationClock.restart();
            }
        };

    // Edit cells
    auto editCell = [&](sf::Vector2i mouse, bool erase)
        {
            float x = static_cast<float>(mouse.x) - offsetX;
            float y = static_cast<float>(mouse.y) - offsetY;

            if (x < 0 || y < 0 ||
                x >= cols * cellSize ||
                y >= rows * cellSize)
            {
                return;
            }

            int col = static_cast<int>(x / cellSize);
            int row = static_cast<int>(y / cellSize);

            Position clicked{ row, col };

            if (erase)
            {
                if (clicked == start || clicked == goal)
                {
                    return;
                }

                if (grid.getCell(row, col) == CellType::Wall)
                {
                    grid.setCell(row, col, CellType::Empty);
                    clearPath();
                }
            }
            else if (mode == EditMode::Wall)
            {
                if (clicked == start || clicked == goal)
                {
                    return;
                }

                if (grid.getCell(row, col) != CellType::Wall)
                {
                    grid.setCell(row, col, CellType::Wall);
                    clearPath();
                }
            }
            else if (mode == EditMode::Start)
            {
                if (clicked == start || clicked == goal)
                {
                    return;
                }

                grid.setCell(row, col, CellType::Empty);
                start = clicked;
                clearPath();
            }
            else if (mode == EditMode::Goal)
            {
                if (clicked == start || clicked == goal)
                {
                    return;
                }

                grid.setCell(row, col, CellType::Empty);
                goal = clicked;
                clearPath();
            }
        };

    // Main loop
    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Keyboard controls
            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
                else if (key->code == sf::Keyboard::Key::Num1)
                {
                    mode = EditMode::Wall;
                }
                else if (key->code == sf::Keyboard::Key::Num2)
                {
                    mode = EditMode::Start;
                }
                else if (key->code == sf::Keyboard::Key::Num3)
                {
                    mode = EditMode::Goal;
                }
                else if (key->code == sf::Keyboard::Key::M)
                {
                    heuristic = HeuristicType::Manhattan;
                    clearPath();
                }
                else if (key->code == sf::Keyboard::Key::E)
                {
                    heuristic = HeuristicType::Euclidean;
                    clearPath();
                }
                else if (key->code == sf::Keyboard::Key::O)
                {
                    heuristic = HeuristicType::Octile;
                    clearPath();
                }
                else if (key->code == sf::Keyboard::Key::Enter ||
                    key->code == sf::Keyboard::Key::Space)
                {
                    runSearch();
                }
                else if (key->code == sf::Keyboard::Key::P)
                {
                    togglePause();
                }
                else if (key->code == sf::Keyboard::Key::R)
                {
                    replayAnimation();
                }
                else if (key->code == sf::Keyboard::Key::C)
                {
                    grid = Grid(rows, cols);
                    clearPath();
                }
            }

            // Mouse controls
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2i pos = mouse->position;

                bool insideGrid = contains(
                    pos,
                    offsetX,
                    offsetY,
                    cols * cellSize,
                    rows * cellSize
                );

                if (mouse->button == sf::Mouse::Button::Right)
                {
                    erasingWalls = insideGrid;
                    editCell(pos, true);
                }
                else if (mouse->button == sf::Mouse::Button::Left)
                {
                    drawingWalls =
                        insideGrid && mode == EditMode::Wall;

                    // Heuristic selector
                    if (contains(pos, 741, 134, 108, 36))
                    {
                        heuristic = HeuristicType::Manhattan;
                        clearPath();
                    }
                    else if (contains(pos, 856, 134, 108, 36))
                    {
                        heuristic = HeuristicType::Euclidean;
                        clearPath();
                    }
                    else if (contains(pos, 971, 134, 108, 36))
                    {
                        heuristic = HeuristicType::Octile;
                        clearPath();
                    }

                    // Edit tools
                    else if (contains(pos, 741, 217, 108, 36))
                    {
                        mode = EditMode::Wall;
                    }
                    else if (contains(pos, 856, 217, 108, 36))
                    {
                        mode = EditMode::Start;
                    }
                    else if (contains(pos, 971, 217, 108, 36))
                    {
                        mode = EditMode::Goal;
                    }

                    // Actions
                    else if (contains(pos, 741, 297, 338, 42))
                    {
                        runSearch();
                    }
                    else if (contains(pos, 741, 350, 163, 38))
                    {
                        grid = Grid(rows, cols);
                        clearPath();
                    }
                    else if (contains(pos, 916, 350, 163, 38))
                    {
                        clearPath();
                    }
                    else if (contains(pos, 741, 400, 163, 36))
                    {
                        togglePause();
                    }
                    else if (contains(pos, 916, 400, 163, 36))
                    {
                        replayAnimation();
                    }
                    else
                    {
                        editCell(pos, false);
                    }
                }
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonReleased>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    drawingWalls = false;
                }

                if (mouse->button == sf::Mouse::Button::Right)
                {
                    erasingWalls = false;
                }
            }
        }

        // Draw walls by dragging
        if (window.hasFocus() && mode == EditMode::Wall)
        {
            sf::Vector2i mouse =
                sf::Mouse::getPosition(window);

            if (drawingWalls &&
                sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
            {
                editCell(mouse, false);
            }

            if (erasingWalls &&
                sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
            {
                editCell(mouse, true);
            }
        }

        // Animate explored cells
        if (!paused &&
            phase == AnimationPhase::Exploring &&
            animationClock.getElapsedTime().asSeconds() >= 0.025f)
        {
            Position current = result.explored[exploredStep];

            visibleExplored[current.row][current.col] = true;

            exploredStep++;
            animationClock.restart();

            if (exploredStep >= result.explored.size())
            {
                phase = result.path.empty()
                    ? AnimationPhase::Finished
                    : AnimationPhase::DrawingPath;
            }
        }

        // Animate shortest path
        if (!paused &&
            phase == AnimationPhase::DrawingPath &&
            animationClock.getElapsedTime().asSeconds() >= 0.065f)
        {
            Position current = result.path[pathStep];

            visiblePath[current.row][current.col] = true;

            pathStep++;
            animationClock.restart();

            if (pathStep >= result.path.size())
            {
                phase = AnimationPhase::Finished;
            }
        }

        window.clear(background);

        // Application title
        drawText(
            "A* PATHFINDING SIMULATOR",
            35, 23, 24, white, true
        );

        drawText(
            "Interactive pathfinding and heuristic visualization",
            35, 62, 14, muted, false
        );

        // Grid background
        drawRect(
            20, 91, 680, 552,
            sf::Color(22, 30, 43),
            borderColor
        );

        // Draw grid
        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                cell.setPosition(sf::Vector2f(
                    offsetX + col * cellSize,
                    offsetY + row * cellSize
                ));

                Position pos{ row, col };

                if (pos == start)
                {
                    cell.setFillColor(startColor);
                }
                else if (pos == goal)
                {
                    cell.setFillColor(goalColor);
                }
                else if (grid.getCell(row, col) == CellType::Wall)
                {
                    cell.setFillColor(sf::Color(85, 100, 120));
                }
                else if (visiblePath[row][col])
                {
                    cell.setFillColor(pathColor);
                }
                else if (visibleExplored[row][col])
                {
                    cell.setFillColor(exploredColor);
                }
                else
                {
                    cell.setFillColor(sf::Color(35, 45, 62));
                }

                if (phase == AnimationPhase::Exploring &&
                    exploredStep > 0 &&
                    pos == result.explored[exploredStep - 1] &&
                    !(pos == start) &&
                    !(pos == goal))
                {
                    cell.setFillColor(currentColor);
                }

                window.draw(cell);
            }
        }

        // Legend
        drawText(
            "MAP LEGEND",
            35, 661, 16, accent, true
        );

        drawRect(35, 699, 15, 15, startColor, startColor);
        drawText("START", 60, 696, 13, white, false);

        drawRect(158, 699, 15, 15, goalColor, goalColor);
        drawText("GOAL", 183, 696, 13, white, false);

        drawRect(273, 699, 15, 15, exploredColor, exploredColor);
        drawText("EXPLORED", 298, 696, 13, white, false);

        drawRect(423, 699, 15, 15, pathColor, pathColor);
        drawText("SHORTEST PATH", 448, 696, 13, white, false);

        drawRect(
            35, 735, 15, 15,
            sf::Color(85, 100, 120),
            sf::Color(85, 100, 120)
        );

        drawText(
            "WALLS",
            60, 732, 13, white, false
        );

        drawText(
            "Draw obstacles, choose a heuristic and run A*.",
            35, 791, 15, muted, false
        );

        // Control panel
        drawRect(
            720, 25, 390, 855,
            panelColor, borderColor
        );

        drawText(
            "CONTROL PANEL",
            741, 43, 21, white, true
        );

        drawText(
            "Interactive A* algorithm visualization",
            741, 75, 13, muted, false
        );

        // Heuristic selector
        drawText(
            "HEURISTIC",
            741, 107, 14, accent, true
        );

        drawButton(
            "Manhattan", 741, 134, 108, 36,
            heuristic == HeuristicType::Manhattan
        );

        drawButton(
            "Euclidean", 856, 134, 108, 36,
            heuristic == HeuristicType::Euclidean
        );

        drawButton(
            "Octile", 971, 134, 108, 36,
            heuristic == HeuristicType::Octile
        );

        // Edit tools
        drawText(
            "EDIT TOOL",
            741, 190, 14, accent, true
        );

        drawButton(
            "Walls", 741, 217, 108, 36,
            mode == EditMode::Wall
        );

        drawButton(
            "Start", 856, 217, 108, 36,
            mode == EditMode::Start
        );

        drawButton(
            "Goal", 971, 217, 108, 36,
            mode == EditMode::Goal
        );

        // Actions
        drawText(
            "ACTIONS",
            741, 270, 14, accent, true
        );

        drawButton(
            "START SEARCH",
            741, 297, 338, 42, true
        );

        drawButton(
            "Clear Walls",
            741, 350, 163, 38, false
        );

        drawButton(
            "Clear Path",
            916, 350, 163, 38, false
        );

        drawButton(
            paused ? "Resume" : "Pause",
            741, 400, 163, 36, paused
        );

        drawButton(
            "Replay",
            916, 400, 163, 36, false
        );

        // Animation status
        drawText(
            "ANIMATION",
            741, 449, 14, accent, true
        );

        std::string status = "Ready";

        if (paused)
        {
            status = "Paused";
        }
        else if (phase == AnimationPhase::Exploring)
        {
            status = "Exploring nodes...";
        }
        else if (phase == AnimationPhase::DrawingPath)
        {
            status = "Drawing shortest path...";
        }
        else if (phase == AnimationPhase::Finished)
        {
            status = result.path.empty()
                ? "No route available"
                : "Search completed";
        }

        drawText(
            status, 741, 471, 13, white, false
        );

        // Progress bar
        float progress = 0.0f;

        if (searched)
        {
            size_t total =
                result.explored.size() + result.path.size();

            size_t completed = exploredStep + pathStep;

            if (total > 0)
            {
                progress =
                    static_cast<float>(completed) /
                    static_cast<float>(total);
            }
            else
            {
                progress = 1.0f;
            }
        }

        drawRect(
            741, 500, 338, 9,
            buttonColor, buttonColor
        );

        if (progress > 0.0f)
        {
            drawRect(
                741, 500, 338.0f * progress, 9,
                accent, accent
            );
        }

        drawText(
            "Expanded: " + std::to_string(exploredStep) +
            " / " + std::to_string(result.explored.size()),
            741, 515, 13, muted, false
        );

        // Permanent controls
        drawText(
            "CONTROLS",
            741, 549, 14, accent, true
        );

        drawText(
            "Left mouse: use selected tool",
            741, 572, 13, white, false
        );

        drawText(
            "Right mouse: erase walls",
            741, 592, 13, white, false
        );

        drawText(
            "1/2/3: Tool  M/E/O: Heuristic  P: Pause",
            741, 613, 12, muted, false
        );

        // Results card
        const float cardX = 735.0f;
        const float cardY = 642.0f;
        const float cardWidth = 360.0f;
        const float cardHeight = 232.0f;

        drawRect(
            cardX, cardY,
            cardWidth, cardHeight,
            sf::Color(17, 29, 43),
            accent
        );

        // Small chart icon
        drawRect(
            751, 663, 5, 7,
            accent, accent
        );

        drawRect(
            760, 658, 5, 12,
            accent, accent
        );

        drawRect(
            769, 654, 5, 16,
            accent, accent
        );

        drawText(
            "SEARCH RESULTS",
            786, 651, 17, white, true
        );

        // Result status
        std::string resultStatus = "Ready to search";
        sf::Color resultStatusColor = muted;
        sf::Color statusBackground(37, 53, 70);

        if (searched)
        {
            if (phase != AnimationPhase::Finished)
            {
                resultStatus = "Visualizing search...";
                resultStatusColor = accent;
            }
            else if (result.path.empty())
            {
                resultStatus = "No path found!";
                resultStatusColor = errorColor;
                statusBackground = sf::Color(85, 37, 48);
            }
            else
            {
                resultStatus = "Path found!";
                resultStatusColor = successColor;
                statusBackground = sf::Color(17, 74, 57);
            }
        }

        drawRect(
            747, 685, 336, 37,
            statusBackground, statusBackground
        );

        sf::CircleShape statusCircle(7.0f);
        statusCircle.setPosition(sf::Vector2f(759, 697));
        statusCircle.setFillColor(resultStatusColor);
        window.draw(statusCircle);

        drawText(
            resultStatus,
            782, 689, 18, resultStatusColor, true
        );

        // Statistics
        std::string stepsValue = "--";
        std::string costValue = "--";
        std::string expandedValue = "--";
        std::string timeValue = "--";

        if (searched)
        {
            expandedValue =
                std::to_string(result.explored.size());

            timeValue = formatNumber(searchTime) + " ms";

            if (!result.path.empty())
            {
                stepsValue =
                    std::to_string(result.path.size() - 1);

                costValue = formatNumber(pathCost);
            }
        }

        const std::string labels[5] =
        {
            "Steps",
            "Cost",
            "Explored Nodes",
            "Execution Time",
            "Heuristic"
        };

        const std::string values[5] =
        {
            stepsValue,
            costValue,
            expandedValue,
            timeValue,
            getHeuristicName()
        };

        for (int i = 0; i < 5; i++)
        {
            float y = 728.0f + i * 27.0f;

            // Small accent marker
            drawRect(
                752, y + 7, 5, 5,
                accent, accent
            );

            drawText(
                labels[i],
                768, y,
                15, muted, false
            );

            drawRightText(
                values[i],
                1077, y,
                16, white
            );

            if (i < 4)
            {
                drawRect(
                    751, y + 25,
                    327, 1,
                    borderColor, borderColor
                );
            }
        }

        window.display();
    }

    return 0;
}
