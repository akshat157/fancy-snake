#include <raylib.h>
#include <raymath.h>

#include <deque>
#include <queue>

Color COLOR_NEUTRAL = {173, 204, 96, 255};
Color COLOR_PRIMARY = {43, 51, 24, 255};

int cellSize = 30;
int cellCount = 25;
int offset = 50;

double lastUpdateTime = 0;

bool eventTriggered(double interval) {
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval) {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

bool elementInDeque(std::deque<Vector2> dq, Vector2 elm) {
    for (size_t i = 0; i < dq.size(); i++) {
        if (Vector2Equals(dq[i], elm)) return true;
    }
    return false;
}

bool isOpposite(Vector2 a, Vector2 b) { return a.x == -b.x && a.y == -b.y; }

class Food {
    Texture2D texture;

   public:
    Vector2 pos;

    Food(std::deque<Vector2> snakeBody) {
        Image image = LoadImage("resources/food.png");
        ImageResize(&image, cellSize / 2, cellSize / 2);

        texture = LoadTextureFromImage(image);
        UnloadImage(image);

        pos = createAtRandomPos(snakeBody);
    }

    void draw() {
        float x = pos.x * cellSize + (cellSize / 4.0f) + offset;
        float y = pos.y * cellSize + (cellSize / 4.0f) + offset;
        DrawTexture(texture, x, y, WHITE);
    }

    Vector2 getRandomCell() {
        float x = GetRandomValue(0, 24);
        float y = GetRandomValue(0, 24);

        return Vector2{x, y};
    }

    Vector2 createAtRandomPos(std::deque<Vector2> snakeBody) {
        Vector2 nextPos = getRandomCell();
        while (elementInDeque(snakeBody, nextPos)) {
            nextPos = getRandomCell();
        }
        return nextPos;
    }

    ~Food() { UnloadTexture(texture); }
};

class Snake {
    Vector2 initialDir = {1, 0};
    std::deque<Vector2> initialBody = {Vector2{5, 8}, Vector2{4, 8}, Vector2{3, 8}};
    std::deque<Vector2> body = initialBody;

   public:
    Vector2 direction = initialDir;
    Vector2 nextDirection = {1, 0};
    bool addPart = false;

    void draw() {
        for (size_t i = 0; i < body.size(); i++) {
            float x = body[i].x;
            float y = body[i].y;

            float w = (float)cellSize;
            float h = (float)cellSize;

            Rectangle part = Rectangle{x * cellSize + offset, y * cellSize + offset, w, h};
            DrawRectangleRounded(part, 0.5, 6, COLOR_PRIMARY);
        }
    }

    void update() {
        if (!Vector2Equals(direction, nextDirection)) {
            direction = nextDirection;
        }

        if (addPart) {
            addPart = false;
        } else {
            body.pop_back();
        }
        Vector2 newHeadPos = Vector2Add(body[0], direction);
        body.push_front(newHeadPos);
    }

    void reset() { body = initialBody; }

    Vector2 getHead() { return body[0]; }
    std::deque<Vector2> getBody() { return body; }
};

class Game {
   public:
    Snake snake = Snake();
    Food food = Food(snake.getBody());

    float speed = 2;
    int score = 0;

    Vector2 queuedDirection = {1, 0};

    Sound eatSound;
    Sound wallSound;

    bool isRunning = false;

    std::queue<Vector2> inputs;

    Game() {
        InitAudioDevice();
        eatSound = LoadSound("resources/sounds/eat.mp3");
        wallSound = LoadSound("resources/sounds/wall.mp3");
    }

    void draw() {
        food.draw();
        snake.draw();
    }

    void update() {
        if (!isRunning) {
            return;
        }

        if (!inputs.empty()) {
            snake.nextDirection = inputs.front();
            inputs.pop();
        }
        snake.update();

        checkCollisionWithFood();
        checkCollisionWithEdge();
        checkCollisionWithSelf();
        increaseSpeed();
    }

    void addInput(Vector2 d) {
        if (inputs.size() >= 3) return;

        Vector2 refDirection = inputs.empty() ? snake.nextDirection : inputs.back();

        if (Vector2Equals(refDirection, d) || isOpposite(refDirection, d)) {
            return;
        }

        inputs.push(d);
    }

    void increaseSpeed() {
        if (score == 5) {
            speed += 0.5;
        } else if (score != 0 && score % 10 == 0 && speed <= 10) {
            speed += 0.1;
        }
    }

    void checkCollisionWithFood() {
        if (Vector2Equals(snake.getHead(), food.pos)) {
            food.pos = food.createAtRandomPos(snake.getBody());
            snake.addPart = true;
            score += 1;
            PlaySound(eatSound);
        }
    }

    void checkCollisionWithEdge() {
        Vector2 head = snake.getHead();

        if (head.x >= cellCount || head.x < 0 || head.y >= cellCount || head.y < 0) {
            gameOver();
        }
    }

    void checkCollisionWithSelf() {
        std::deque<Vector2> headlessBody = snake.getBody();
        headlessBody.pop_front();

        if (elementInDeque(headlessBody, snake.getHead())) {
            gameOver();
        }
    }

    void gameOver() {
        PlaySound(wallSound);
        while (!inputs.empty()) {
            inputs.pop();
        }
        snake.reset();
        food.pos = food.createAtRandomPos(snake.getBody());
        score = 0;
        speed = 2;
        isRunning = false;
    }

    ~Game() {
        UnloadSound(eatSound);
        UnloadSound(wallSound);
        CloseAudioDevice();
    }
};

int main(int argc, char* argv[]) {
    const int SCREEN_WIDTH = cellSize * cellCount + 2 * offset;
    const int SCREEN_HEIGHT = cellSize * cellCount + 2 * offset;
    const char* GAME_TITLE = "Fancy Snake!";

    Rectangle rectWall = Rectangle{offset - 6.0f, offset - 5.0f, cellSize * cellCount + 10.0f,
                                   cellSize * cellCount + 10.f};

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    SetTargetFPS(60);

    {
        Game game = Game();

        while (WindowShouldClose() == false) {
            BeginDrawing();

            if (eventTriggered((1.0f / game.speed))) {
                game.update();
            }

            if (IsKeyPressed(KEY_P)) {
                game.isRunning = !game.isRunning;
            }

            if (IsKeyPressed(KEY_R)) {
                game.isRunning = false;
                game.gameOver();
            }

            if (IsKeyPressed(KEY_UP)) {
                game.addInput({0, -1});
                game.isRunning = true;
            }

            if (IsKeyPressed(KEY_DOWN)) {
                game.addInput({0, 1});
                game.isRunning = true;
            }

            if (IsKeyPressed(KEY_RIGHT)) {
                game.addInput({1, 0});
                game.isRunning = true;
            }

            if (IsKeyPressed(KEY_LEFT)) {
                game.addInput({-1, 0});
                game.isRunning = true;
            }

            ClearBackground(COLOR_NEUTRAL);
            DrawRectangleLinesEx(rectWall, 5.0f, COLOR_PRIMARY);

            DrawText(GAME_TITLE, offset - 5, 10, 30, COLOR_PRIMARY);
            DrawText(TextFormat("Score: %i", game.score), offset - 5,
                     offset + cellSize * cellCount + 10 + 10, 30, COLOR_PRIMARY);
            game.draw();
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}
