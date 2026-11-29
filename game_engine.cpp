#include "game_engine.hpp"

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <string>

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
      _direction(Direction::Right), _painter(new Painter()), _gameOver(false), _score(0)
{
}

void GameEngine::Init()
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    LoadScores();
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
    RecordScore();
}

void GameEngine::Draw()
{
    const int width = _board.GetWidth();
    const int height = _board.GetHeight();
    std::vector<std::string> image(static_cast<std::size_t>(height), std::string(static_cast<std::size_t>(width), ' '));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {
                image[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = '#';
            }
        }
    }

    const Point food = _apple.GetPosition();
    image[static_cast<std::size_t>(food.y)][static_cast<std::size_t>(food.x)] = '*';
    const std::deque<Point>& body = _snake.GetBody();
    for (const Point& segment : body) {
        image[static_cast<std::size_t>(segment.y)][static_cast<std::size_t>(segment.x)] = 'O';
    }

    std::cout << "\n\n";
    _painter->DrawImage(image);
    _painter->WriteText(Point(0, height + 1), "Scor: " + std::to_string(_score) + " | W A S D + Enter | Q pentru iesire\n");
}

void GameEngine::ReadInput()
{
    std::string command;
    std::cout << "Directie: ";
    if (!(std::cin >> command) || command.empty()) {
        _gameOver = true;
        return;
    }

    const char key = static_cast<char>(std::tolower(static_cast<unsigned char>(command.front())));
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

void GameEngine::LoadScores()
{
    std::ifstream input("scores.txt");
    _highScores.assign(std::istream_iterator<int>(input), std::istream_iterator<int>());
    std::sort(_highScores.begin(), _highScores.end(), std::greater<int>());
    _highScores.erase(std::unique(_highScores.begin(), _highScores.end()), _highScores.end());
    if (_highScores.size() > 10) {
        _highScores.resize(10);
    }
}

void GameEngine::RecordScore()
{
    if (_score <= 0 || std::find(_highScores.begin(), _highScores.end(), _score) != _highScores.end()) {
        return;
    }

    const std::vector<int> previous = _highScores;
    _highScores.push_back(_score);
    std::sort(_highScores.begin(), _highScores.end(), std::greater<int>());
    _highScores.erase(std::unique(_highScores.begin(), _highScores.end()), _highScores.end());
    if (_highScores.size() > 10) {
        _highScores.resize(10);
    }

    const bool unchanged = std::equal(previous.begin(), previous.end(), _highScores.begin(), _highScores.end());
    if (unchanged) {
        return;
    }

    std::ofstream output("scores.txt");
    std::copy(_highScores.begin(), _highScores.end(), std::ostream_iterator<int>(output, "\n"));
}
