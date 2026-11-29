#include "game_engine.hpp"

#include <cctype>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {
bool IsOpposite(Direction first, Direction second)
{
    return (first == Direction::Top && second == Direction::Bottom) ||
           (first == Direction::Bottom && second == Direction::Top) ||
           (first == Direction::Left && second == Direction::Right) ||
           (first == Direction::Right && second == Direction::Left);
}

class TerminalInputMode {
public:
#ifdef _WIN32
    TerminalInputMode() = default;
    ~TerminalInputMode() = default;
#else
    TerminalInputMode() : _changed(false)
    {
        if (::isatty(STDIN_FILENO) && ::tcgetattr(STDIN_FILENO, &_original) == 0) {
            termios raw = _original;
            raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
            raw.c_cc[VMIN] = 0;
            raw.c_cc[VTIME] = 0;
            _changed = (::tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0);
        }
    }

    ~TerminalInputMode()
    {
        if (_changed) {
            ::tcsetattr(STDIN_FILENO, TCSANOW, &_original);
        }
    }

private:
    termios _original;
    bool _changed;
#endif
};

bool TryReadKey(char& key)
{
#ifdef _WIN32
    if (!_kbhit()) {
        return false;
    }
    int pressed = _getch();
    if (pressed == 0 || pressed == 224) {
        _getch();
        return false;
    }
    key = static_cast<char>(pressed);
    return true;
#else
    fd_set readable;
    FD_ZERO(&readable);
    FD_SET(STDIN_FILENO, &readable);
    timeval timeout = {0, 0};
    if (::select(STDIN_FILENO + 1, &readable, nullptr, nullptr, &timeout) <= 0) {
        return false;
    }
    return ::read(STDIN_FILENO, &key, 1) == 1;
#endif
}
}

GameEngine::GameEngine()
    : _board(40, 20), _snake(Point(10, 10)), _apple(Point(20, 10)),
      _direction(Direction::Right), _painter(std::make_unique<Painter>()), _gameOver(false), _score(0)
{
}

void GameEngine::Init()
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    PlaceApple();
}

void GameEngine::Run()
{
    [[maybe_unused]] TerminalInputMode inputMode;
    const std::chrono::milliseconds frameDuration(200);
    while (!_gameOver) {
        Draw();
        ReadInput();
        if (!_gameOver) {
            Update();
            std::this_thread::sleep_for(frameDuration);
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

    _painter->DrawImage(image);
    _painter->WriteText(Point(0, height + 1), "Scor: " + std::to_string(_score) + " | W A S D fara Enter | Q pentru iesire\n");
}

void GameEngine::ReadInput()
{
    char pressed = '\0';
    if (!TryReadKey(pressed)) {
        return;
    }

    const char key = static_cast<char>(std::tolower(static_cast<unsigned char>(pressed)));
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

void GameEngine::RecordScore()
{
    if (!_scoreStorage.SaveScore(_score)) {
        std::cout << "Nu s-a putut salva scorul in scores.json.\n";
        return;
    }

    const std::vector<int> scores = _scoreStorage.Load();
    if (!scores.empty()) {
        std::cout << "Scoruri maxime: ";
        std::copy(scores.begin(), scores.end(), std::ostream_iterator<int>(std::cout, " "));
        std::cout << '\n';
    }
}

