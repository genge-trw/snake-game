#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <deque>
#include <iostream>
#include <random>
#include <fstream>
#include <string>
#include <algorithm>

// Screen dimensions
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

// Snake segment size
const int SNAKE_SIZE = 20;

// Game speed (milliseconds per frame)
const int GAME_SPEED = 100;

// Directions
enum Direction {
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

// Snake structure
struct Snake {
    std::deque<SDL_Point> segments;
    Direction dir;
    bool alive;
};

// Food structure
struct Food {
    SDL_Point position;
};

// Global random device and generator
std::random_device rd;
std::mt19937 generator(rd());

// Function to generate random food position
Food generateFood(const Snake& snake) {
    std::uniform_int_distribution<> distX(0, (SCREEN_WIDTH / SNAKE_SIZE) - 1);
    std::uniform_int_distribution<> distY(0, (SCREEN_HEIGHT / SNAKE_SIZE) - 1);

    Food food;
    bool collision;
    do {
        collision = false;
        food.position = { distX(generator) * SNAKE_SIZE, distY(generator) * SNAKE_SIZE };
        for (const auto& segment : snake.segments) {
            if (food.position.x == segment.x && food.position.y == segment.y) {
                collision = true;
                break;
            }
        }
    } while (collision);
    return food;
}

// Function to load high score
int loadHighScore() {
    std::ifstream file("highscore.txt");
    int highscore = 0;
    if (file.is_open()) {
        file >> highscore;
        file.close();
    }
    return highscore;
}

// Function to save high score
void saveHighScore(int highscore) {
    std::ofstream file("highscore.txt");
    if (file.is_open()) {
        file << highscore;
        file.close();
    }
}

// Function to render text
void renderText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text, int x, int y, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (surface == nullptr) {
        std::cerr << "Unable to render text surface! SDL_ttf Error: " << TTF_GetError() << std::endl;
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == nullptr) {
        std::cerr << "Unable to create texture from rendered text! SDL Error: " << SDL_GetError() << std::endl;
        SDL_FreeSurface(surface);
        return;
    }
    SDL_Rect renderQuad = { x, y, surface->w, surface->h };
    SDL_RenderCopy(renderer, texture, nullptr, &renderQuad);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

int main(int argc, char* args[]) {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    if (TTF_Init() == -1) {
        std::cerr << "SDL_ttf could not initialize! SDL_ttf Error: " << TTF_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    window = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Load font (you might need to provide a path to a .ttf file)
    font = TTF_OpenFont("lazy.ttf", 28); // Assuming lazy.ttf is in the same directory as the executable
    if (font == nullptr) {
        std::cerr << "Failed to load font! SDL_ttf Error: " << TTF_GetError() << std::endl;
        // Continue without font, or handle error appropriately
    }

    // Initialize snake
    Snake snake;
    snake.segments.push_front({ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 });
    snake.dir = STOP;
    snake.alive = true;

    // Initialize food
    Food food = generateFood(snake);

    int score = 0;
    int highscore = loadHighScore();

    bool quit = false;
    SDL_Event e;

    Uint32 lastTick = SDL_GetTicks();

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            } else if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_UP:
                        if (snake.dir != DOWN) snake.dir = UP;
                        break;
                    case SDLK_DOWN:
                        if (snake.dir != UP) snake.dir = DOWN;
                        break;
                    case SDLK_LEFT:
                        if (snake.dir != RIGHT) snake.dir = LEFT;
                        break;
                    case SDLK_RIGHT:
                        if (snake.dir != LEFT) snake.dir = RIGHT;
                        break;
                    case SDLK_ESCAPE:
                        quit = true;
                        break;
                }
            }
        }

        Uint32 currentTick = SDL_GetTicks();
        if (currentTick - lastTick >= GAME_SPEED) {
            lastTick = currentTick;

            if (snake.alive && snake.dir != STOP) {
                // Move snake
                SDL_Point head = snake.segments.front();
                switch (snake.dir) {
                    case UP:
                        head.y -= SNAKE_SIZE;
                        break;
                    case DOWN:
                        head.y += SNAKE_SIZE;
                        break;
                    case LEFT:
                        head.x -= SNAKE_SIZE;
                        break;
                    case RIGHT:
                        head.x += SNAKE_SIZE;
                        break;
                    default:
                        break;
                }
                snake.segments.push_front(head);

                // Check for food collision
                if (head.x == food.position.x && head.y == food.position.y) {
                    score += 10; // Increase score
                    food = generateFood(snake); // Generate new food
                } else {
                    snake.segments.pop_back(); // Remove tail segment if no food eaten
                }

                // Check for wall collision
                if (head.x < 0 || head.x >= SCREEN_WIDTH || head.y < 0 || head.y >= SCREEN_HEIGHT) {
                    snake.alive = false;
                }

                // Check for self-collision
                for (size_t i = 1; i < snake.segments.size(); ++i) {
                    if (head.x == snake.segments[i].x && head.y == snake.segments[i].y) {
                        snake.alive = false;
                        break;
                    }
                }
            } else if (!snake.alive) {
                // Game over logic
                if (score > highscore) {
                    highscore = score;
                    saveHighScore(highscore);
                }
                // Optionally, add a way to restart or show game over screen
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF); // Black background
        SDL_RenderClear(renderer);

        // Draw snake
        SDL_SetRenderDrawColor(renderer, 0x00, 0xFF, 0x00, 0xFF); // Green snake
        for (const auto& segment : snake.segments) {
            SDL_Rect fillRect = { segment.x, segment.y, SNAKE_SIZE, SNAKE_SIZE };
            SDL_RenderFillRect(renderer, &fillRect);
        }

        // Draw food
        SDL_SetRenderDrawColor(renderer, 0xFF, 0x00, 0x00, 0xFF); // Red food
        SDL_Rect fillRect = { food.position.x, food.position.y, SNAKE_SIZE, SNAKE_SIZE };
        SDL_RenderFillRect(renderer, &fillRect);

        // Render score and high score
        if (font != nullptr) {
            SDL_Color textColor = { 255, 255, 255, 255 }; // White color
            renderText(renderer, font, "Score: " + std::to_string(score), 10, 10, textColor);
            renderText(renderer, font, "High Score: " + std::to_string(highscore), 10, 40, textColor);

            if (!snake.alive) {
                renderText(renderer, font, "Game Over! Press ESC to quit.", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT / 2 - 20, textColor);
            }
        }

        SDL_RenderPresent(renderer);
    }

    // Clean up TTF
    if (font != nullptr) {
        TTF_CloseFont(font);
    }
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
