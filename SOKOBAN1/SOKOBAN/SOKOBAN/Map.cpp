#include "Map.h"
#include <fstream>
#include <iostream>

Map::Map(const std::string& filename, int tileSize) : tileSize(tileSize), player(nullptr) {
    if (!wallTexture.loadFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\images\\wall.png")) {
        std::cerr << "Failed to load wall texture!" << std::endl;
    }
    if (!playerTexture.loadFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\images\\worker.png")) {
        std::cerr << "Failed to load player texture!" << std::endl;
    }
    if (!floorTexture.loadFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\images\\floor.png")) {
        std::cerr << "Failed to load floor texture!" << std::endl;
    }
    if (!boxTexture.loadFromFile("D:\\PBL2\\SOKOBAN1\\SOKOBAN\\SOKOBAN\\images\\box.png")) {
        std::cerr << "Failed to load box texture!" << std::endl;
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Khong the mo file map: " << filename << std::endl;
        return;
    }

    std::string line;
    int y = 0;
    while (std::getline(file, line)) {
        for (int x = 0; x < (int)line.size(); x++) {
            char c = line[x];
            if (c == '#') {
                walls.emplace_back(x, y, tileSize);
                walls.back().setTexture(wallTexture);
            }
            else if (c == '@') {
                player = new Player(x, y, tileSize);
                player->setTexture(playerTexture);
            }
            else if (c == '$') {
                boxes.emplace_back(x, y, tileSize);
                boxes.back().setTexture(boxTexture);
            }
            else if (c == '.' || c == ' ') {
                floors.emplace_back(x, y, tileSize);
                floors.back().setTexture(floorTexture);
            }
        }
        y++;
    }
    file.close();
}

Map::~Map() {
    delete player;
}

void Map::draw(sf::RenderWindow& window) {
    for (auto& floor : floors) {
        floor.draw(window);
    }
    for (auto& wall : walls) {
        wall.draw(window);
    }
    for (auto& box : boxes) {
        box.draw(window);
    }
    if (player) player->draw(window);
}

Player* Map::getPlayer() {
    return player;
}
bool Map::isWall(int x, int y) const {
    return std::any_of(walls.begin(), walls.end(),
        [x, y](const Wall& wall) {
            return wall.getX() == x && wall.getY() == y;
        });
}

bool Map::isBox(int x, int y) const {
    return std::any_of(boxes.begin(), boxes.end(),
        [x, y](const Box& box) {
            return box.getX() == x && box.getY() == y;
        });
}

Box* Map::getBoxAt(int x, int y) {
    for (auto& box : boxes) {
        if (box.getX() == x && box.getY() == y) {
            return &box;
        }
    }
    return nullptr;
}

bool Map::isValidMove(int x, int y) {
    if (isWall(x, y)) {
        return false;
    }
    return true;
}

bool Map::moveBox(Box* box, int dx, int dy) {
    int newX = box->getX() + dx;
    int newY = box->getY() + dy;

    if (!isWall(newX, newY) && !isBox(newX, newY)) {
        box->setPosition(newX, newY);
        return true;
    }
    return false;
}

bool Map::tryMovePlayer(int dx, int dy) {
    if (!player) return false;

    int newX = player->getX() + dx;
    int newY = player->getY() + dy;

    if (isWall(newX, newY)) {
        return false;
    }

    Box* box = getBoxAt(newX, newY);
    if (box) {
        if (!moveBox(box, dx, dy)) {
            return false;
        }
    }

    player->setPosition(newX, newY);
    return true; // Trả về true nếu di chuyển thành công
}