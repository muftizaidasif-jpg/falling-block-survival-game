## 🎮 Project Overview

Falling Block Survival is a 2D arcade-style survival game developed using C++ and raylib. The objective is to survive for as long as possible while avoiding falling blocks. Players must move around the screen, avoid obstacles, and try to achieve the highest score possible. The game includes a lives system, score tracking, increasing difficulty, and a high-score feature that saves the player's best result. Additionally, shields can spawn which grant 5 seconds to use as immunity incase the user hits a block.

## 🕹️ Gameplay & Features

The game challenges players to avoid falling blocks while staying alive for as long as possible. The player moves around the screen to dodge incoming obstacles, and the score increases as they continue surviving. As the game progresses, the falling blocks become faster, making it more difficult to stay alive.

Key features include:
- **Player Movement:** Move around the screen to avoid falling blocks.
- **Lives System:** Players have a limited number of lives.
- **Score Tracking:** Earn points by surviving longer.
- **Increasing Difficulty:** Falling blocks become faster as the game progresses.
- **High Score:** The game saves the player's best score.
- **Pause Feature:** Press P to pause the game.

## ⚙️ Development Process

I developed this game in C++ using the raylib graphics library. I started by setting up the game window and creating the basic player movement and falling block mechanics. I then organized the program using classes, including a Player class and a FallingBlock class, to manage the different objects in the game.

After implementing the main gameplay, I added features such as the lives system, score tracking, increasing difficulty, and high-score saving. I also worked on improving the user interface by adding information to the screen, including the current score, best score, remaining lives, and pause instructions. Throughout development, I tested the game and made changes to fix bugs and improve the overall gameplay experience.

## 🧩 Challenges & Solutions

One of the main challenges during development was making sure the game mechanics worked correctly together. I had to troubleshoot issues with the falling block speeds, especially when restarting the game, because the difficulty needed to reset properly. I also worked on improving the user interface so that important information, such as the player's remaining lives, current score, and best score, was easy to see.

Another challenge was implementing the high-score system so that the best score could be saved between game sessions. I used file handling in C++ to store and retrieve the high score. Testing these features helped me identify problems, fix bugs, and make the game more reliable.

## 💻 Technologies Used

The following technologies and programming concepts were used to develop this project:

- **C++:** Main programming language used to build the game.
- **raylib:** Graphics library used to create the game window, draw objects, and handle player input.
- **Object-Oriented Programming:** Used classes such as Player and FallingBlock to organize the game.
- **File Handling:** Used to save and load the player's high score.
- **Vectors:** Used to manage the falling blocks during gameplay.

## 📸 Screenshots & Demo

The screenshots below show the game during development and demonstrate the final gameplay experience. They highlight the game interface, player movement, falling obstacles, and score tracking.

### Gameplay Screenshot

![Gameplay Screenshot](screenshots/gameplay.png)

### Game Over Screenshot

![Game Over Screenshot](screenshots/game-over.png)

### 🎥 Video Demonstration

Watch my one-minute walkthrough of the Falling Block Survival Game, where I demonstrate the gameplay, explain its features, and discuss how I developed it using C++ and raylib.

[▶️ Watch the Gameplay Demo](https://www.youtube.com/watch?v=WGqW4NQeXCI)
