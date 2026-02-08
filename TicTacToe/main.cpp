#include <SFML/Graphics.hpp>
#include "TicTacToe.h"
#include <iostream>
#include <ctime>

using namespace std;

enum State { MENU, GAME };

int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode({ 600, 850 }), "Tic Tac Toe Pro");
    TicTacToe game;
    game.loadScores();

    State currentState = MENU;
    int diff = 1;
    bool aiWaiting = false;
    sf::Clock aiClock;
    string diffLabels[] = { "NONE", "EASY", "MEDIUM", "HARD" };

    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        cout << "Error: Place a .ttf font file in the project directory." << endl;
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* mouseClick = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseClick->button == sf::Mouse::Button::Left) {
                    sf::Vector2i m = sf::Mouse::getPosition(window);

                    if (currentState == MENU) {
                        // Start Button (200, 200, 200x80)
                        if (m.x > 200 && m.x < 400 && m.y > 200 && m.y < 280) {
                            game.reset();
                            aiWaiting = false;
                            currentState = GAME;
                        }
                        // Load Button (200, 320, 200x80)
                        if (m.x > 200 && m.x < 400 && m.y > 320 && m.y < 400) {
                            if (game.loadGame("save.txt")) {
                                aiWaiting = false;
                                currentState = GAME;
                            }
                        }
                        // Difficulty Toggle (200, 440, 200x80)
                        if (m.x > 200 && m.x < 400 && m.y > 440 && m.y < 520) {
                            diff = (diff % 3) + 1;
                        }
                        // Reset Score Button (200, 540, 200x50)
                        if (m.x > 200 && m.x < 400 && m.y > 540 && m.y < 590) {
                            game.resetScore();
                        }
                    }
                    else if (currentState == GAME) {
                        // Click on board
                        if (m.y < 600 && !aiWaiting && game.checkWinner() == ' ' && !game.isFull()) {
                            int slot = (m.y / 200) * 3 + (m.x / 200);
                            if (game.makeMove(slot)) {
                                char win = game.checkWinner();
                                if (win == 'X') game.addWin();
                                else if (!game.isFull()) {
                                    aiWaiting = true;
                                    aiClock.restart();
                                }
                                else if (game.isFull()) game.addDraw();
                            }
                        }
                        // Save & Quit (50, 630, 200x50)
                        if (m.x > 50 && m.x < 250 && m.y > 630 && m.y < 680) {
                            game.saveGame("save.txt");
                            currentState = MENU;
                        }
                        // Reset Game (350, 630, 200x50)
                        if (m.x > 350 && m.x < 550 && m.y > 630 && m.y < 680) {
                            game.reset();
                            aiWaiting = false;
                        }
                    }
                }
            }
        }

        // AI Turn logic with 1 second delay
        if (aiWaiting && aiClock.getElapsedTime().asSeconds() >= 1.0f) {
            game.switchPlayer();
            game.makeMove(game.getBestMove(diff));
            char win = game.checkWinner();
            if (win == 'O') game.addLoss();
            else if (game.isFull() && win == ' ') game.addDraw();
            game.switchPlayer();
            aiWaiting = false;
        }

        window.clear(sf::Color(30, 30, 30));

        if (currentState == MENU) {
            sf::Text title(font, "TIC TAC TOE", 50);
            title.setPosition({ 150.f, 50.f });
            window.draw(title);

            auto drawBtn = [&](float y, string txt, sf::Color clr, float h = 80.f) {
                sf::RectangleShape b({ 200.f, h });
                b.setPosition({ 200.f, y });
                b.setFillColor(clr);
                window.draw(b);
                sf::Text t(font, txt, 20);
                auto bounds = t.getLocalBounds();
                t.setOrigin({ bounds.size.x / 2.f, bounds.size.y / 2.f });
                t.setPosition({ 300.f, y + h / 2.f });
                window.draw(t);
                };

            drawBtn(200, "START", sf::Color::Green);
            drawBtn(320, "LOAD", sf::Color::Blue);
            drawBtn(440, diffLabels[diff], sf::Color(100, 100, 100));
            drawBtn(540, "RESET SCORES", sf::Color(150, 50, 50), 50.f);
        }
        else {
            // Grid
            for (int i = 1; i < 3; i++) {
                sf::RectangleShape h({ 600.f, 5.f }); h.setPosition({ 0.f, i * 200.f }); window.draw(h);
                sf::RectangleShape v({ 5.f, 600.f }); v.setPosition({ i * 200.f, 0.f }); window.draw(v);
            }
            // Symbols
            auto b = game.getBoard();
            for (int i = 0; i < 9; i++) {
                if (b[i] != ' ') {
                    sf::Text t(font, string(1, b[i]), 100);
                    t.setFillColor(b[i] == 'X' ? sf::Color::Cyan : sf::Color::Red);
                    t.setPosition({ (i % 3) * 200.f + 65.f, (i / 3) * 200.f + 30.f });
                    window.draw(t);
                }
            }
            // Footer UI
            sf::Text scoreT(font, game.getScoreString(), 30);
            scoreT.setPosition({ 180.f, 750.f });
            window.draw(scoreT);

            // Game State Text
            char win = game.checkWinner();
            string status = aiWaiting ? "AI is thinking..." : (win != ' ' ? "Winner: " + string(1, win) : (game.isFull() ? "Draw!" : "Your Turn"));
            sf::Text stat(font, status, 25);
            stat.setFillColor(sf::Color::Yellow);
            stat.setPosition({ 200.f, 700.f });
            window.draw(stat);

            // Save/Quit and Reset Buttons
            sf::RectangleShape sbtn({ 200.f, 50.f }); sbtn.setPosition({ 50.f, 630.f }); sbtn.setFillColor(sf::Color(80, 80, 80)); window.draw(sbtn);
            sf::RectangleShape rbtn({ 200.f, 50.f }); rbtn.setPosition({ 350.f, 630.f }); rbtn.setFillColor(sf::Color(120, 40, 40)); window.draw(rbtn);

            // --- SAVE & QUIT TEXT ---
            sf::Text txtSave(font, "SAVE & QUIT", 20);
            sf::FloatRect saveBounds = txtSave.getLocalBounds();
            txtSave.setOrigin({ saveBounds.size.x / 2.f, saveBounds.size.y / 2.f });
            // Center of sbtn: x = 50 + 100, y = 630 + 25
            txtSave.setPosition({ 150.f, 655.f });
            window.draw(txtSave);

            // --- RESET TEXT ---
            sf::Text txtReset(font, "RESET GAME", 20);
            sf::FloatRect resetBounds = txtReset.getLocalBounds();
            txtReset.setOrigin({ resetBounds.size.x / 2.f, resetBounds.size.y / 2.f });
            // Center of rbtn: x = 350 + 100, y = 630 + 25
            txtReset.setPosition({ 450.f, 655.f });
            window.draw(txtReset);
        }
        window.display();
    }
    return 0;
}