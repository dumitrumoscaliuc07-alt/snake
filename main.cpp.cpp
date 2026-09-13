#include <iostream>
#include <conio.h>
#include <windows.h>
#include <deque>
#include <cstdlib>
#include <ctime>

struct Position {
    int x;
    int y;
};

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

class GameEngine {
private:
    std::deque<Position> snake;
    Position food;
    Direction direction;
    bool gameOver;
    int score;

public:
    GameEngine() {
        snake.push_back({ 10, 10 });
        snake.push_back({ 9, 10 });
        snake.push_back({ 8, 10 });

        food = { 20, 10 };
        direction = Direction::Right;
        gameOver = false;
        score = 0;

        srand(static_cast<unsigned>(time(nullptr)));
    }

    void input() {
        if (_kbhit()) {
            char key = _getch();

            if (key == 'w' && direction != Direction::Down)
                direction = Direction::Up;
            else if (key == 's' && direction != Direction::Up)
                direction = Direction::Down;
            else if (key == 'a' && direction != Direction::Right)
                direction = Direction::Left;
            else if (key == 'd' && direction != Direction::Left)
                direction = Direction::Right;
            else if (key == 27)
                gameOver = true;
        }
    }

    void update() {
        Position head = snake.front();

        if (direction == Direction::Up) head.y--;
        if (direction == Direction::Down) head.y++;
        if (direction == Direction::Left) head.x--;
        if (direction == Direction::Right) head.x++;

        if (head.x <= 0 || head.x >= 39 ||
            head.y <= 0 || head.y >= 19) {
            gameOver = true;
            return;
        }

        snake.push_front(head);

        if (head.x == food.x && head.y == food.y) {
            score++;
            food.x = 1 + rand() % 38;
            food.y = 1 + rand() % 18;
        }
        else {
            snake.pop_back();
        }
    }

    void render() {
        system("cls");

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 40; x++) {

                if (x == 0 || x == 39 || y == 0 || y == 19) {
                    std::cout << "#";
                }
                else if (x == food.x && y == food.y) {
                    std::cout << "*";
                }
                else {
                    bool printed = false;

                    for (const auto& part : snake) {
                        if (part.x == x && part.y == y) {
                            std::cout << "O";
                            printed = true;
                            break;
                        }
                    }

                    if (!printed)
                        std::cout << " ";
                }
            }

            std::cout << '\n';
        }

        std::cout << "Score: " << score << "\n";
        std::cout << "Controls: W A S D | ESC = exit\n";
    }

    bool isGameOver() const {
        return gameOver;
    }
};

int main() {
    GameEngine game;

    while (!game.isGameOver()) {
        game.input();
        game.update();
        game.render();
        Sleep(120);
    }

    std::cout << "\nGame Over!\n";
    system("pause");

    return 0;
}