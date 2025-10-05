#include "Game.h"
#include <iostream>
using namespace std;

Game::Game() : window(sf::VideoMode(800, 600), "Sokoban"), currentMap(nullptr), gameState(GameState::MENU) {
    window.setFramerateLimit(60);

    if (!backgroundMusic.openFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\hi.ogg")) {
        cerr << "Failed to load background music!" << endl;
    }

    if (!moveSoundBuffer.loadFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\step.ogg")) {
        cerr << "Failed to load move sound!" << endl;
    }
    moveSound.setBuffer(moveSoundBuffer);

    menu.loadResources();
}

Game::~Game() {
    cleanupGame();
}

void Game::run() {
    backgroundMusic.setLoop(true);
    backgroundMusic.play();

    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (gameState == GameState::MENU) {
            menu.handleEvent(event, window);
        }
        else if (gameState == GameState::PLAYING) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    gameState = GameState::MENU;
                    menu.setState(MenuState::MENU);
                    cleanupGame();
                }

                // XU LY PHIM U DE UNDO
                else if (event.key.code == sf::Keyboard::U) {
                    if (currentMap) {
                        currentMap->undo();
                        cout << "Undo! Con lai " << currentMap->getMoveCount() << " nuoc di." << endl;
                    }
                }

                else if (currentMap) {
                    bool moved = false;
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                        moved = currentMap->tryMovePlayer(0, -1);
                    }
                    else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                        moved = currentMap->tryMovePlayer(0, 1);
                    }
                    else if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
                        moved = currentMap->tryMovePlayer(-1, 0);
                    }
                    else if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
                        moved = currentMap->tryMovePlayer(1, 0);
                    }

                    if (moved) {
                        playMoveSound();
                    }
                }
            }
        }
    }
}

void Game::playMoveSound() {
    moveSound.play();
}

void Game::update() {
    if (gameState == GameState::MENU) {
        menu.update();

        MenuState menuState = menu.getState();
        if (menuState == MenuState::PLAYING) {
            gameState = GameState::PLAYING;
            initializeGame();
        }
        else if (menuState == MenuState::EXIT) {
            window.close();
        }
    }
    else if (gameState == GameState::PLAYING) {
    }
}

void Game::render() {
    window.clear();

    if (gameState == GameState::MENU) {
        menu.draw(window);
    }
    else if (gameState == GameState::PLAYING) {
        if (currentMap) {
            currentMap->draw(window);
        }
    }

    window.display();
}

void Game::initializeGame() {
    cleanupGame();
    currentMap = new Map("map1.txt", 32);
    cout << "Game initialized!" << endl;
}

void Game::cleanupGame() {
    if (currentMap) {
        delete currentMap;
        currentMap = nullptr;
    }
}