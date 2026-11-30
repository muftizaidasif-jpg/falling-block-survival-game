/// @file game.cpp
/// @brief CS 141 Group Project Base Template

// For raylib graphics
#include <vector>
#include <fstream>
#include "raylib-cpp.hpp"
#include "cs141random.h"
// C++ Libraries

// User-Created Classes

class Player {
public:
    int x =450;
    int y = 470;
    int width =50;
    int height= 30;
    int speed= 6;
    int lives =3;
    int invincibilityFrames =0;


    void Move() {
        if (raylib::Keyboard::IsKeyDown(KEY_LEFT)||
        raylib::Keyboard::IsKeyDown(KEY_A)){
            x -= speed;
        }

        if (raylib::Keyboard::IsKeyDown(KEY_RIGHT)||
        raylib::Keyboard::IsKeyDown(KEY_D)) {
            x+=speed;
        }
        //keep player inside screen
        if (x<0) {
            x=0;
        }
        if (x + width> 960){
            x = 960-width;
        }
        
    }
    
  void Draw() {
    if (invincibilityFrames ==0|| 
    (invincibilityFrames/6)%2==0){
        int centerX= x + width/2;
        Color cyan = {0,220,255,255};
        Color darkBlue= {15,35,75,255};
        Color lightBlue = {120,240,255,255};
        DrawCircle(centerX, y +height +5, 9, Color{0,120,255,70});

        DrawTriangle(Vector2{(float)(x-10),(float)(y+height)},
        Vector2{(float)(x+12), (float)(y+5)},
        Vector2{(float)(x+22), (float)(y+height)},
        cyan);

        DrawTriangle(
            Vector2{(float)(x+width),(float)(y+height)},
            Vector2{(float)(x+width-12),(float)y},
            Vector2{(float)(x+width-17),(float)(y+height)},
            cyan
        );
        DrawTriangle(
            Vector2{(float)centerX,(float)(y-10)},
            Vector2{(float)(x+width),(float)(y+height)},
            Vector2{(float)x,(float)(y+height)},
            cyan
        );
        DrawTriangle(
            Vector2{(float)centerX, (float)(y-4)},
            Vector2{(float)(x+width-7),(float)(y+height-4)},
            Vector2{(float)(x+7),(float)(y+height-4)},
            darkBlue
        );

        DrawEllipse(centerX,y+10,5,8, lightBlue);

        DrawRectangle(centerX-9, y+height-2,5,6,SKYBLUE);
        DrawRectangle(centerX+4, y+height -2,5,6, SKYBLUE);
    }
  }
   
};

class FallingBlock {
public:
    int x = 200;
    int y =0;
    int width =40;
    int height =40;
    int speed = 4;

    void Move(RNG141& rng, int screenWidth, int screenHeight){
        y += speed;
        
        if (y > screenHeight){
            y = -height;
            x = rng.getRandom(0, screenWidth - width);

        }
    }
    void Draw() {
        Color blockColor = {250,50,120,255};
        DrawRectangle( x+10,y-25,width-20,20,Color{255,50,120,35});
        DrawRectangle(x+12, y-50,width-24,20,Color{255,50,120,20});
        DrawRectangle(x+14,y-75, width-28,20, Color{255,50,120,10});
        DrawRectangle(x-4,y-4,width+8,height+8,Color{255,40,120,45});
        DrawRectangleLinesEx(Rectangle{(float)x,(float)y,(float)width,(float)height},3,blockColor);
        DrawRectangle(x+6,y+6, width-12,3,blockColor);
        DrawCircle(x+width/2, y+height/2, 5,blockColor);
    }
    
   
};


bool CheckPlayerCollision(const Player& player, const FallingBlock& block) {
    return CheckCollisionRecs(
        Rectangle{(float)player.x,(float)player.y,(float)player.width,(float)player.height},
        Rectangle{(float)block.x,(float)block.y, (float)block.width,(float)block.height}
    );
}
void DrawBackground(int screenWidth, int screenHeight) {
    ClearBackground(Color{10,14,35,255});

    for (int x =0; x< screenWidth; x +=40){
        DrawLine(x,0,x,screenHeight, Color{25,35,65,255});
    }
    for (int y=0; y<screenHeight; y+= 40){
        DrawLine(0,y,screenWidth,y, Color{25,35,65,255});
    }
    DrawRectangleLinesEx(
        Rectangle{20,20, (float)screenWidth -40,
        (float)screenHeight -40},
        2,
        Color{0,200,255,255}
    );
    DrawRectangle(20,20,60,3,SKYBLUE);
    DrawRectangle(20,20,3,60,SKYBLUE);
    DrawRectangle(screenWidth -80,20,60,3,SKYBLUE);
    DrawRectangle(screenWidth-23,20,3,60,SKYBLUE);

    DrawRectangle(20,screenHeight-23,60,3,SKYBLUE);
    DrawRectangle(20,screenHeight -80,3,60,SKYBLUE);

    DrawRectangle(screenWidth-80, screenHeight -23,60,3, SKYBLUE);
    DrawRectangle(screenWidth-23,screenHeight-80,3,60,SKYBLUE);
}
void DrawHUD(int lives, int score) {
    DrawRectangle(30,30,250,75, Color{10,25,55,220});
    DrawRectangleLinesEx(Rectangle{30,30,250,75},2,Color{0,180,230,255});
    DrawText("LIVES", 45, 40, 15, SKYBLUE);
    for (int i =0; i<3; i++) {
        int heartX= 45+i*35;
        if(i<lives) {
            DrawText("<3",heartX,62,25,PINK);
        } else {
            DrawText("<3",heartX,62,25,GRAY);
        }
        }

    DrawText("SCORE", 175,40,15, SKYBLUE);
    DrawText(
        TextFormat("%06i",score),
        175,65,25,WHITE
    );
    }
int LoadHighScore() {
    int highScore =0;
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        file >>highScore;
        file.close();
    }
    return highScore;
}
void SaveHighScore(int highScore) {
    std::ofstream file("highscore.txt");
    if (file.is_open()) {
        file <<highScore;
        file.close();
    }
}



int main() 
{
    // Define base 16:9 resolution (matches zyBooks/cloud IDE optimal size)
    const int screenWidth = 960;
    const int screenHeight = 540;

    // ==========================================================================
    // OBJECT INSTANTIATION PHASE
    // Useful for objects that do not need to be created within the game loop.
    // ==========================================================================
    
    // Initialize the window using the raylib-cpp wrapper
    raylib::Window window(screenWidth, screenHeight, "Dodge the Blocks");
    window.SetTargetFPS(60);

    Player player;
    bool gameOver = false;
    bool gameStarted = false;
    int score = 0;
    int currentDifficulty = 0;
    int highScore = LoadHighScore();
    //SHIELDS
    int shieldFrames= 0;
    int shieldSpawnTimer = 0;
    bool shieldAvailable = false;
    int shieldX =0;
    int shieldY= -30;
    const int shieldSize =30;
    bool paused = false;
  
   RNG141 rng;
   std::vector<FallingBlock> blocks;

   for (int i = 0; i < 3; i++){
       FallingBlock block;

       block.x = rng.getRandom(0, screenWidth - block.width);
       block.y = -block.height - i * 180;

       blocks.push_back(block);
   }



    // Instantiate non-dynamic Text objects
    //raylib::Text titleText("Group Project Fall 2026!", 30, raylib::Color::RayWhite());


    // Main game loop
    while (!window.ShouldClose()) 
    {
        if(!gameStarted && raylib::Keyboard::IsKeyPressed(KEY_ENTER)){
            gameStarted = true;
        }
        //pause
        if(gameStarted && !gameOver && raylib::Keyboard::IsKeyPressed(KEY_P)){
            paused = !paused;
        }
        // ==========================================
        // PHASE: UPDATE LOGIC & ACT ON USER INPUT
        // ==========================================
        if(!gameOver && gameStarted && !paused) {
        player.Move();
        if (shieldFrames > 0) {
            shieldFrames--;
        }
        if(!shieldAvailable) {
            shieldSpawnTimer++;
            if (shieldSpawnTimer >=600) {
                shieldAvailable = true;
                shieldX = rng.getRandom(40,screenWidth - shieldSize-40);
                shieldY = -shieldSize;
                shieldSpawnTimer =0;
            }
        }
        if(shieldAvailable) {
            shieldY +=3;
            if(shieldY >screenHeight) {
                shieldAvailable = false;
                shieldSpawnTimer = 0;
            }
            Rectangle playerRect = {
                (float)player.x, (float)player.y, (float)player.width, (float)player.height
            };
            Rectangle shieldRect = {(float)shieldX,(float)shieldY,(float)shieldSize,(float)shieldSize};
            if(CheckCollisionRecs(playerRect, shieldRect)) {
                shieldFrames =300;
                shieldAvailable =false;
                shieldSpawnTimer =0;
            

            }
        }
        int newDifficulty = score/50;
        if (newDifficulty>currentDifficulty) {
            currentDifficulty = newDifficulty;
            for(int i = 0; i <static_cast<int>(blocks.size()); i++){
                blocks.at(i).speed +=1;
            }
        }
        //block.Move(rng);
        for (int i = 0; i < static_cast<int>(blocks.size()); i++) {
           // blocks.at(i).Move(rng, screenWidth, screenHeight);
           blocks.at(i).y += blocks.at(i).speed;
           if (blocks.at(i).y > screenHeight){
            score +=10;
            blocks.at(i).y = -blocks.at(i).height;
            blocks.at(i).x = rng.getRandom(0,screenWidth -blocks.at(i).width);
           }

           //if(blocks.at(i).y > screenHeight) {
            //score+=10;
           //}
          // blocks.at(i).Move(rng, screenWidth, screenHeight);
        }
      
        if(player.invincibilityFrames >0){
            player.invincibilityFrames--;
    
        }
        if(player.invincibilityFrames == 0 && player.lives > 0) {
            for(int i=0; i <static_cast<int>(blocks.size()); i++){
                if(CheckPlayerCollision(player, blocks.at(i))) {
                    if (shieldFrames>0) {
                        shieldFrames = 0;
                    }
                    else {
                        player.lives--;
                        player.invincibilityFrames =60;
                    }
                    blocks.at(i).y = -blocks.at(i).height;
                    blocks.at(i).x = rng.getRandom(0,screenWidth - blocks.at(i).width);
                    break;
                }
            }
        }
        //if(player.invincibilityFrames ==0 && player.lives >0) {
        //    for(int i =0; i<blocks.size(); i++){
        //        if (CheckPlayerCollision(player,blocks.at(i))){
        //            player.lives--;
        //            player.invincibilityFrames =60;
                    
        //            blocks.at(i).y = -blocks.at(i).height;

        //            blocks.at(i).x =
        //                rng.getRandom(0, screenWidth - blocks.at(i).width);
        //            break;
        //        }
        //    }
       // }
        if (player.lives <=0) {
            gameOver =true;
            if (score > highScore) {
                highScore = score;
                SaveHighScore(highScore);
            }
        }
        }
        if(gameOver && raylib::Keyboard::IsKeyPressed(KEY_R)){
            player.lives =3;
            score =0;
            currentDifficulty=0;
            player.x = 450;
            player.invincibilityFrames = 0;
            shieldFrames =0;
            shieldSpawnTimer = 0;
            shieldAvailable = false;
            paused = false;
            for (int i = 0; i < static_cast<int>(blocks.size()); i++) {
                blocks.at(i).y = -blocks.at(i).height- i * 180;

                blocks.at(i).x =
                    rng.getRandom(0, screenWidth - blocks.at(i).width);
                blocks.at(i).speed =4;
            

            }
            gameOver =false;
        }

        
        // Toggle fullscreen on F11 press
        if (raylib::Keyboard::IsKeyPressed(KEY_F11)) 
        {
            window.ToggleFullscreen();
        }



        // ==========================================
        // PHASE: DRAWING
        // ==========================================
        
        
        window.BeginDrawing();
        //window.ClearBackground(raylib::Color::Black());
        DrawBackground(screenWidth, screenHeight);
        if (!gameStarted){
            DrawText("DODGE THE BLOCKS", 220,150,50,SKYBLUE);
            DrawText("PRESS P TO PAUSE", 380,100,18 , LIGHTGRAY);
            DrawText("SURVIVE AS LONG AS YOU CAN", 290, 220,20, WHITE);
            DrawText("MOVE: A/D OR ARROW KEYS", 310,290,20,LIGHTGRAY);
            if ((GetTime() - (int)GetTime())< 0.35) {
            DrawText("PRESS ENTER TO START", 310, 380,25,PINK);
            const char* startHighScoreText = TextFormat("HIGH SCORE: %06i", highScore);
            DrawText( startHighScoreText, screenWidth/2-
            MeasureText(startHighScoreText, 25)/2,430,25,GOLD);
            //DrawText(TextFormat("HIGH SCORE: %06i", highScore), 350,430,25 , GOLD);
        }

        }

       else if(!gameOver) {
            DrawText("DODGE THE BLOCKS",300,100,40,WHITE);
            player.Draw();
            if (shieldAvailable) {
                DrawCircle(
                    shieldX +shieldSize/2, shieldY +shieldSize/2, shieldSize/2,Color{0,150,255,80});
                DrawCircleLines(shieldX+shieldSize/2, shieldY +shieldSize/2, shieldSize/2, SKYBLUE);
                DrawText("+", shieldX +8, shieldY+2, 25,WHITE);                    
            }
            if (shieldFrames>0) {
                DrawCircleLines(player.x+player.width/2,player.y +player.height/2, 42,SKYBLUE);
                DrawCircleLines( player.x +player.width/2, player.y+player.height/2,45,Color{0,150,255,120});
                DrawText(TextFormat("SHIELD: %i", (shieldFrames +59)/60),800,45,20,SKYBLUE);
            }
            for (int i = 0; i < static_cast<int>(blocks.size()); i++) {
                blocks.at(i).Draw();
            }
            //DrawText(TextFormat("Lives: %i", player.lives),20,20,25,WHITE);
            DrawHUD(player.lives, score);
            if (paused) {
                DrawRectangle(0,0,screenWidth,screenHeight, Color{0,0,0,190});
                const char* pauseTitle = "PAUSED";
                DrawText(pauseTitle, screenWidth/2-MeasureText(pauseTitle, 55)/2,190,55,SKYBLUE);
                const char* resumeText = "Press P to RESUME";
                DrawText(resumeText, screenWidth/2 - MeasureText(resumeText, 25)/2,280,25,WHITE);
                const char* pauseMessage = "GAME PAUSED";
                DrawText(pauseMessage, screenWidth/2 - MeasureText(pauseMessage, 18)/2, 340,18,LIGHTGRAY);

            }

        }
        else {
            DrawRectangle(0,0, screenWidth, screenHeight, Color{0,0,0,180});
            DrawText("GAME OVER", 300, 150, 55, RED);
            DrawText("You ran out of lives",350,230,22,WHITE);
            DrawText("FINAL SCORE", 390, 290, 20, SKYBLUE);
            const char* bestScoreText = TextFormat("BEST SCORE: %06i", highScore);
            //DrawText( bestScoreText, screenWidth/2 -MeasureText(bestScoreText, 20)/2,370,20,GOLD);
            //DrawText(TextFormat("BEST SCORE: %06i", highScore), 385,365,20,GOLD);
            DrawText(bestScoreText, 345, 370,20,GOLD);
            DrawText(TextFormat("%06i",score), 400, 320, 35, WHITE);
            DrawText("Press R to restart", 325,400,25,GREEN);
        }
        window.EndDrawing();

       
    }

    return 0;
}
