# Space Shooter 1045

Space Shooter 1045 is a classic arcade-style shooter game built in C++ with the SplashKit library. Inspired by retro games like *Space Invaders* and *Galaga*. Control your spaceship, dodge asteroids, and destroy enemies to get the high score!

## Features

* **Main Menu & Game States**: A complete game flow with a main menu, leaderboard screen, and a game-over screen.
* **Player Controls**: Full control to move the ship with the arrow keys, rotate (`A`/`D`), and fire projectiles (`Spacebar`).
* **Dynamic HUD**: An in-game HUD shows the current score, remaining lives, and active power-ups with icons.
* **Multiple Enemy Types**:
    * **Standard Enemies**: Move to a point and fire bullets.
    * **Homing Enemies**: Track and follow the player's movements.
    * **Rotating Enemies**: Fire bullets in a circular pattern.
* **Obstacles**: Asteroids fly across the screen, posing a threat to the player.
* **Power-Up System**:
    * **Extra Life**: Instantly grants the player an additional life.
    * **Shield**: A temporary shield that protects the player from damage.
    * **Multi-Shot**: A temporary boost that allows the player to fire multiple bullets at once.
* **Persistent Leaderboard**: Top 10 scores are saved to and loaded from a local `leaderboard.json` file, persisting between game sessions.
* **Audio**: Immersive background music and sound effects for shooting, explosions, and power-ups.
* **Visuals & Animations**:
    * Pixel-art graphics and fonts.
    * Explosion animations when enemies and rocks are destroyed.
* **Increasing Difficulty**: The game becomes more challenging as your score increases, spawning more enemies that move and shoot faster.

## Tech Stack

* **Language**: C++
* **Core Library**: **SplashKit SDK** (used for graphics, audio, input handling, JSON, and animations) 
* **External Library**: **stduuid** (a header-only library used for generating unique IDs for game object timers) 

## Getting Started

Follow these instructions to compile and run the project on your local machine.

### Prerequisites

1.  **SplashKit**: You must have the SplashKit SDK installed and configured for your environment.
2.  **`stduuid` Library**: This project requires the `uuid.h` header file.
    * Download the header file from the repository: [https://github.com/mariusbancila/stduuid](https://github.com/mariusbancila/stduuid)
    * Place the `uuid.h` file inside the `include/` folder in the project's root directory.

### Installation & Running

1.  **Resources**: Ensure the `resources/` folder (containing all images, sounds, fonts, and JSON files) is in the same directory as the final executable.
2.  **Compile**: Open your terminal, navigate to the project's root directory, and run the following command:
    ```zsh
    clang++ -std=c++20 src/*.cpp -o spaceshooter -I./include -I SplashKit -framework CoreFoundation
    ```
3.  **Run**: Once compiled, run the executable[cite: 510]:
    ```zsh
    ./spaceshooter
    ```

## Controls

* **Move**: Arrow Keys
* **Rotate**: `A` (Counter-Clockwise) & `D` (Clockwise)
* **Shoot**: `Spacebar`
* **Start Game**: `Spacebar` (from Main Menu)
* **View Leaderboard**: `L` (from Main Menu)
* **Return to Menu**: `Spacebar` (from Game Over / Leaderboard screen)

## Project Structure

The project is built using an Object-Oriented (OOP) design, with responsibilities split into logical classes:

* **`Game`**: The main controller class, managing the game loop, states (`GameState`), and all entity collections.
* **`Entity` (Abstract)**: A base class for all on-screen objects (Player, Enemy, Rock, etc.), defining shared properties like position, sprite, and active state.
* **`Shooter` (Abstract)**: An abstract class encapsulating firing logic, inherited by `Player` and `Enemy`.
* **`Player`**: Manages player input, state (lives, score), and active power-ups.
* **`Enemy` (Hierarchy)**: A base `Enemy` class with specialized subclasses like `HomingEnemy` and `RotatingEnemy`.
* **`PowerUp` (Hierarchy)**: A base `PowerUp` class with subclasses for each power-up type (`ShieldPowerUp`, `MultiShotPowerUp`, etc.).
* **Factories**: `EnemyFactory` and `PowerUpFactory` are used to create and spawn new game objects, decoupling the `Game` class from specific entity types.
* **`Leaderboard`**: Handles loading from and saving scores to the `leaderboard.json` file.

This modular architecture makes the codebase clean, maintainable, and easy to extend.

## Asset Sources & Attributions

All assets used in this project are from open-source repositories and credited to their creators.

### Graphics
* **Player Bullet**: [pngegg.com](https://www.pngegg.com/en/png-nuxqa/download)
* **Spaceship, Enemies**: [OpenGameArt.org](https://opengameart.org/content/spaceship-set-4-pixel-art-space-ships)
* **Asteroid/Rock**: [OpenGameArt.org](https://opengameart.org/content/brown-asteroid)
* **Enemy Bullet**: [Pixilart.com](https://www.pixilart.com/art/bala-roja-sr5z81747d2bcaaws3?ft=collabs&ft_id=)
* **Background**: [norma_2d (X/Twitter)](https://x.com/norma_2d/status/1170004995103690752/photo/1), [Alpha Coders](https://wall.alphacoders.com/big.php?i=885542)
* **Astronaut (Unused)**: [gogoat1 (DeviantArt)](https://www.deviantart.com/gogoat1/art/spaceX-Astronaut-spritesheet-954691698)
* **Explosion Animation**: [OpenGameArt.org](https://opengameart.org/content/pixel-art-explosion-animation)
* **Life Power-up**: [CityPNG.com](https://www.citypng.com/png-download/29972)
* **Shield Power-up**: [pngtree.com](https://pngtree.com/freepng/pixel-art-protection-shield-shape-object-graphic-element-concept-vector_21298248.html)
* **Shielded Player Effect**: [pngtree.com](https://pngtree.com/freepng/cool-blue-circle-pixel-premium-design_6502679.html)

### Fonts
* **Pixel Font**: [cooltext.com](https://cooltext.com/Download-Font-Pixel+4x4?Field=4950322806_Font&LogoId=4950322806)

### Audio
* **Explosion Sound**: Sound Effect by [Lumora Studios](https://pixabay.com/users/lumora_studios-39090352/) from [Pixabay](https://pixabay.com/)
* **Enemy Shoot Sound**: Sound Effect by [freesound_community](https://pixabay.com/users/freesound_community-46691455/) from [Pixabay](https://pixabay.com/)
* **Player Shoot Sound**: Sound Effect by [Jurij](https://pixabay.com/users/soundreality-31074404/) from [Pixabay](https://pixabay.com/)
* **Game Over Sound**: Sound Effect by [freesound_community](https://pixabay.com/users/freesound_community-46691455/) from [Pixabay](https://pixabay.com/)
* **Background Music**: Music by [Serhii Kliets](https://pixabay.com/users/serhii_kliets-36514165/) from [Pixabay](https://pixabay.com/music/)
* **Power-up Sound**: Sound Effect by [freesound_community](https://pixabay.com/users/freesound_community-46691455/) from [Pixabay](https://pixabay.com/)

## License

This project is licensed under the MIT License.