#include "game_engine.hpp"

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>

namespace {
bool IsOpposite(Direction first, Direction second)
{
    return (first == Direction::Top && second == Direction::Bottom) ||
           (first == Direction::Bottom && second == Direction::Top) ||
           (first == Direction::Left && second == Direction::Right) ||
           (first == Direction::Right && second == Direction::Left);
}
}

GameEngine::GameEngine()
    : _board(40, 20), _snake(Point(10, 10)), _apple(Point(20, 10)),
      _direction(Direction::Right), _gameOver(false), _score(0)
{
}

void GameEngine::Init()
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    PlaceApple();
}

void GameEngine::Run()
{
    while (!_gameOver) {
        Draw();
        ReadInput();
        if (!_gameOver) {
            Update();
        }
    }

    Draw();
    std::cout << "Game over. Scor: " << _score << '\n';
}

void GameEngine::Draw()
{
    const int width = _board.GetWidth();
    const int height = _board.GetHeight();
    char** image = new char*[height];
    for (int y = 0; y < height; ++y) {
        image[y] = new char[width];
        for (int x = 0; x < width; ++x) {
            image[y][x] = (x == 0 || y == 0 || x == width - 1 || y == height - 1) ? '#' : ' ';
        }
    }

    const Point food = _apple.GetPosition();
    image[food.y][food.x] = '*';
    const std::vector<Point>& body = _snake.GetBody();
    for (std::vector<Point>::const_iterator it = body.begin(); it != body.end(); ++it) {
        image[it->y][it->x] = 'O';
    }

    std::cout << "\n\n";
    _painter.DrawImage(Point(0, 0), Point(width, height), image);
    std::cout << "Scor: " << _score << " | W A S D + Enter | Q pentru iesire\n";

    for (int y = 0; y < height; ++y) {
        delete[] image[y];
    }
    delete[] image;
}

void GameEngine::ReadInput()
{
    char key = 0;
    std::cout << "Directie: ";
    if (!(std::cin >> key)) {
        _gameOver = true;
        return;
    }

    key = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    Direction requested = _direction;
    if (key == 'w') requested = Direction::Top;
    else if (key == 's') requested = Direction::Bottom;
    else if (key == 'a') requested = Direction::Left;
    else if (key == 'd') requested = Direction::Right;
    else if (key == 'q') {
        _gameOver = true;
        return;
    }

    if (!IsOpposite(_direction, requested)) {
        _direction = requested;
    }
}

void GameEngine::Update()
{
    Point next = _snake.GetPosition();
    switch (_direction) {
    case Direction::Top: --next.y; break;
    case Direction::Bottom: ++next.y; break;
    case Direction::Left: --next.x; break;
    case Direction::Right: ++next.x; break;
    }

    if (next.x <= 0 || next.x >= _board.GetWidth() - 1 ||
        next.y <= 0 || next.y >= _board.GetHeight() - 1 || _snake.IsAt(next)) {
        _gameOver = true;
        return;
    }

    _snake.Move(_direction);
    const Point food = _apple.GetPosition();
    if (next.x == food.x && next.y == food.y) {
        _snake.Eat(_apple);
        ++_score;
        PlaceApple();
    }
}

void GameEngine::PlaceApple()
{
    Point position;
    do {
        position = Point(1 + std::rand() % (_board.GetWidth() - 2),
                         1 + std::rand() % (_board.GetHeight() - 2));
    } while (_snake.IsAt(position));
    _apple = Apple(position);
}
