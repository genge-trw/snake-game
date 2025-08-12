# Snake Game

This is a simple Snake game implemented in C++ using the SDL2 library.

## Features

*   Classic Snake gameplay
*   Snake movement with arrow keys
*   Food generation and consumption
*   Collision detection with walls and self
*   Score counting
*   High score tracking (saved to `highscore.txt`)

## Technologies Used

*   C++
*   SDL2 (Simple DirectMedia Layer)
*   SDL2_ttf (for rendering text)

## How to Build and Run

To build and run this project, you will need CMake and SDL2 development libraries installed on your system. You will also need an SDL2_ttf compatible font file.

1.  **Clone the repository (if you haven't already):**

    ```bash
    git clone <repository_url>
    cd 03_SnakeGame
    ```

2.  **Place a font file:**
    Download a TrueType Font (.ttf) file (e.g., `lazy.ttf`) and place it in the `build` directory after you create it. This font is used to display the score and high score.

3.  **Build the project:**

    ```bash
    mkdir build
    cd build
    cmake ..
    make
    ```

4.  **Run the game:**

    ```bash
    ./SnakeGame
    ```

## Gameplay

*   Use the **Arrow Keys** to control the snake's direction.
*   Eat the red food to grow and increase your score.
*   Avoid colliding with the walls or your own body.
*   Press **ESC** to quit the game.
