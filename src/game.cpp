#include "appConsts.hpp"
#include "pipes.hpp"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#include <raylib.h>
#include <raymath.h>
#pragma GCC diagnostic pop



#include <iostream>
#include <array>
#include <cstddef>





void GreenPipePairs::reusePipe()
{
    if(x > -500)return;

    x +=1500;


    
    int randomHeightDecideder = GetRandomValue(0,window::windowHeight - gameConsts::gapHeight);

      

    heightTop = static_cast<float>( randomHeightDecideder);

    yBottom = static_cast<float>(randomHeightDecideder) +  static_cast<float>(gameConsts::gapHeight);

    heightBottom = (window::windowHeight - heightTop  - gameConsts::gapHeight);


}

void resetPipes(std::array<GreenPipePairs,3>& pipes);

void  GreenPipePairs::drawPipePair()
{
    DrawRectangle(static_cast<int>(x),static_cast<int>(yTop),static_cast<int>(width),static_cast<int>(heightTop),GREEN);
    DrawRectangle(static_cast<int>(x),static_cast<int>(yBottom),static_cast<int>(width),static_cast<int>(heightBottom),GREEN);
}

void initPipes(std::array<GreenPipePairs,3>& pipes)
{

    pipes[0].x = 1000,pipes[0].yTop = 0;

    
    
    int randomHeightDecideder = GetRandomValue(0,window::windowHeight - gameConsts::gapHeight);

    

    pipes[0].heightTop = static_cast<float>(randomHeightDecideder);
    
    pipes[0].yBottom = static_cast<float>(randomHeightDecideder) +  static_cast<float>(gameConsts::gapHeight);

    pipes[0].heightBottom = (window::windowHeight - pipes[0].heightTop  - gameConsts::gapHeight);

    

    for(std::size_t i = 1; i< pipes.size() ; i++)
    {
        pipes[i].x = 1000.0f + (static_cast<float>(i) * 500.0f);
        pipes[i].yTop = 0.0f;

        randomHeightDecideder = GetRandomValue(0,window::windowHeight - gameConsts::gapHeight);

      

        pipes[i].heightTop = static_cast<float>(randomHeightDecideder);

        pipes[i].yBottom = static_cast<float>(randomHeightDecideder) +  gameConsts::gapHeight;

    pipes[i].heightBottom = (window::windowHeight - pipes[i].heightTop  - gameConsts::gapHeight);
    }




}

void movePipes(std::array<GreenPipePairs,3>& pipes,int speed)
{
    for(std::size_t i = 0; i < pipes.size( ) ; i++)
    {
        pipes[i].x -= static_cast<float>(speed);
    }
    

}



class Bird
{
public:
    Bird(Rectangle rectInput)
    {
        this->rect = rectInput;
             
    }

    void copyInfo(Rectangle rectInput)
    {
         this->rect = rectInput;
    }

    void setSprite(Texture2D spriteInput)
    {
        this->sprite = spriteInput;
    }

    ~Bird()
    {
        
    }

    Rectangle rect;
    bool isBirdAlive = true;
    Texture2D sprite;
    int score = 0;
};



void initGameWindow();

void calculatePhysics(Bird& player,bool& birdIsAlive,std::array<GreenPipePairs,3>& pipes);
void didTheBirdHitPipe(Bird & bird,std::array<GreenPipePairs,3>& pipes);
namespace state
{
    constexpr int paused = 100;
    constexpr int playing = 200;
    constexpr int dead = 300;
    constexpr int menuScreen = 400;
}





int main()
{
    initGameWindow();
    std::array<GreenPipePairs,3> pipePairs;

    initPipes(pipePairs);




    int currentState = state::menuScreen;
    
    int textPosX1 = 400;
    int textPosX2 = 0;

    Image backgroundImg;
    Image birdImg;

    birdImg = LoadImage("../textures/bird.png");

    backgroundImg = LoadImage("../textures/background.jpg");
    Texture2D backgroundTexture = LoadTextureFromImage(backgroundImg);
   
    Texture2D birdText;

    std::cout << IsImageValid(backgroundImg) << '\n' <<
     IsTextureValid(backgroundTexture) << '\n';    

    birdText = LoadTextureFromImage(birdImg);

    UnloadImage(backgroundImg);
    UnloadImage(birdImg);
 
    
   


    Bird bird(Rectangle {(window::windowWidth / 4),(window::windowHeight / 2),
    (window::windowWidth / 18) + 35,(window::windowWidth / 18) -10});

        if(IsImageValid(birdImg) && IsTextureValid(birdText))bird.setSprite(birdText);
   
    while (!WindowShouldClose()) 
    {BeginDrawing();ClearBackground(GRAY);
        
        if(!bird.isBirdAlive)
        {
            currentState = state::dead;
        }




        DrawTexture(backgroundTexture,textPosX1,0,WHITE);
        DrawTexture(backgroundTexture,textPosX2,0,WHITE);
        DrawTexture(bird.sprite,static_cast<int>(bird.rect.x),static_cast<int>(bird.rect.y),WHITE); 
        for(std::size_t i = 0; i < pipePairs.size(); i++){pipePairs[i].drawPipePair();}



        switch (currentState)
        {
        case state::menuScreen : 
        {
            DrawText("press enter to play!",(window::windowWidth / 9) ,window::windowHeight / 4,32,WHITE);
            if (IsKeyPressed(KEY_SPACE))
            {
                currentState = state::playing;
                bird.rect.y -= 100;
            }
        }
            
        break;
        case state::dead :
        {
            
            DrawText("You Died!",(window::windowWidth / 9) + 75
             ,window::windowHeight / 4,32,WHITE);

            DrawText("Press Enter to Play Again",(window::windowWidth / 9) - 25
             ,window::windowHeight / 3,28,WHITE);



            if (IsKeyPressed(KEY_SPACE))
            {   
                bird.score = 0;
                resetPipes(pipePairs);
                bird.copyInfo(Rectangle {(window::windowWidth / 4),(window::windowHeight / 2),
                 (window::windowWidth / 18) + 35,(window::windowWidth / 18) - 10});
                bird.isBirdAlive = true;
                
                currentState = state::playing;
                bird.rect.y -= 100;
            }
        }
            
        break;

        case state::paused : 
        {
            if (IsKeyPressed(KEY_TAB) && currentState == state::paused)
        {
            std::cout << "\nGame Unpaused....\n";
            currentState = state::playing;
        }
        }

        break;

        case state::playing : 
        {
     
            if (currentState == state::playing)
            {
                calculatePhysics(bird, bird.isBirdAlive,pipePairs);
                movePipes(pipePairs,gameConsts::speed);
                for(std::size_t i = 0; i < pipePairs.size() ; i++){pipePairs[i].reusePipe();}
            }
            if (textPosX1 <= 0)
                textPosX1 = 400;
            textPosX1 -= gameConsts::speed;
            if (textPosX2 <= -400)
                textPosX2 = 0;
            textPosX2 -= gameConsts::speed;

            if (IsKeyPressed(KEY_SPACE))
            {
                bird.rect.y -= 100;
            }
            else if (IsKeyPressed(KEY_TAB) && currentState == state::playing)
            {

                std::cout << "\nGame paused....\n";
                currentState = state::paused;
            }
        }
        break;


        
        default:
            break;
        }


       

         
       

        




        
       
        
        






            
            
       
     EndDrawing();}

   
    CloseWindow();


    

}






void resetPipes(std::array<GreenPipePairs,3>& pipes)
{
    
    pipes[0].x = 1000;
    pipes[1].x = 1500;
    pipes[2].x = 2000;

    for( auto& pipe : pipes)
    {
        int randomHeightDecideder = GetRandomValue(0,window::windowHeight - gameConsts::gapHeight);

      

        pipe.heightTop = static_cast<float>( randomHeightDecideder);

        pipe.yBottom = static_cast<float>(randomHeightDecideder) +  static_cast<float>(gameConsts::gapHeight);

        pipe.heightBottom = (window::windowHeight - pipe.heightTop  - gameConsts::gapHeight);
    }

    
}












void didTheBirdHitPipe(Bird & bird,std::array<GreenPipePairs,3>& pipes)
{

    //finding the closted pipe in the array

 





    for(const auto& pipe : pipes)
    {   
        
        if( bird.rect.x < pipe.x + pipe.width &&
            bird.rect.x + bird.rect.width > pipe.x &&
            bird.rect.y < pipe.yTop + pipe.heightTop  &&
            bird.rect.y + bird.rect.height > pipe.yTop       
        )
        {
            bird.isBirdAlive = false;
        }
         else if
        (
            bird.rect.x < pipe.x + pipe.width &&
            bird.rect.x + bird.rect.width > pipe.x &&
            bird.rect.y < pipe.yBottom + pipe.heightBottom  &&
            bird.rect.y + bird.rect.height > pipe.yBottom   
        )
        {
            bird.isBirdAlive = false;
        } 
        
    }




}




























void initGameWindow()
{
    SetTraceLogLevel(LOG_FATAL);
    InitWindow(window::windowWidth, window::windowHeight, window::windowName);
    
     Image icon = LoadImage("../textures/icon.png");

    // Set the window icon
    SetWindowIcon(icon);

    // Unload the image from memory after setting the icon (it's no longer needed in RAM)
    UnloadImage(icon);


    SetTargetFPS(60);
}





void calculatePhysics(Bird& player,bool& birdIsAlive,std::array<GreenPipePairs,3>& pipes)
{
    player.rect.y +=4.40f;

    if(player.rect.y < 0)
    {
        player.rect.y = 0;
    }

    didTheBirdHitPipe(player,pipes);

    if(player.rect.y > window::windowHeight)
    {
        birdIsAlive = false;
    }



}







