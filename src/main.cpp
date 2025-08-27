#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <vector>


#include "RenderWindow.hpp"
#include "Entity.hpp"
#include "math.hpp"
#include "utils.hpp"
#include "ui.hpp"


using namespace std;

int main(int argc, char* argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "Hey, SDL_INIT has failed, ERROR message : " << SDL_GetError() << std::endl;
    }

    if (!(IMG_Init(IMG_INIT_PNG))) {
        std::cout << "Hey, IMG has failed, Error Message : " << SDL_GetError() << std::endl;
    }

   if (TTF_Init() == -1) {
    std::cout << TTF_GetError() << std::endl;
    }

    RenderWindow window("Game V1.0", 800, 608);

    // ## Textures ///////////////////////////////////////////////////////////////

    SDL_Texture* apple_texture = window.loadTexture("res/gfx/apple.png");
    SDL_Texture* snake_head_texture = window.loadTexture("res/gfx/head.png");
    SDL_Texture* snake_body_texture = window.loadTexture("res/gfx/body.png");
    SDL_Texture* bg_tile1_tex = window.loadTexture("res/gfx/tile1.png");
    SDL_Texture* bg_tile2_tex = window.loadTexture("res/gfx/tile2.png");
    

    // ## fonts ///////////////////////////////////////////////////////////////////

    // ### Score /////////////////

    SDL_Color score_text_color = {255,255,255};
    int score_textsize = 40;
    TTF_Font* score_font = TTF_OpenFont("res/dev/BitFont.ttf", score_textsize);
    SDL_Texture* score_tex = window.loadFontTexture(score_font , score_text_color, "0");
    Text score_text(MyVector2f(700, 0), score_tex, score_font, "0"); 

    // ### Game Menu /////////////


    // ## Background //////////////////////////////////////////////////////////////


    Background bg;
    bg.setBackground(bg_tile1_tex, bg_tile2_tex);
    

    // # gameplay ////////////////////////////////////////////////////////////////


    int initial_length = 2, initial_direction = 1;
    MyVector2f initial_position = {320 , 320};


    Player player0;
    Entity apple(MyVector2f(64 , 64), apple_texture);
    player0.setDirection(initial_direction);
    player0.getVector().push_back(Entity(initial_position, snake_head_texture));
   
    
    for (int i = 0 ; i < initial_length ; i++) {
        player0.grow(snake_body_texture);
    } 


    SDL_Event event;
    bool gameisrunning = true;



    int direction = initial_direction;
    int gamedelay = 120;
    int delaystep = 1;
    int score = 0;

    // coordinates of the apple
    int rand1, rand2;


    

 

   

    // we have 30 different gamedelays, 300 , 390 380 ... 10
    // 1000 is the slowest, 10 is the fastest
    // we start with 1000

    while(gameisrunning) {

        for(int i = 0 ; i < 25 ; i++) {
            for (int j = 0 ; j < 19 ; j++) {
                window.render(bg.arr[i][j]);
            }
        }

        window.render(score_text);
        window.render(apple);


        if (gamedelay > 50) {
        SDL_Delay(gamedelay - (score + 1) * delaystep);
        }



        while(SDL_PollEvent(&event)) {
            

            if(event.type == SDL_QUIT)
            gameisrunning = false;

            if(event.type == SDL_KEYDOWN) {
                if(event.key.keysym.sym == SDLK_d) {
                   direction = 1;
               }
                else if (event.key.keysym.sym == SDLK_a) {
                    direction = -1;
                }
                else if (event.key.keysym.sym == SDLK_w) {
                    direction = 2;
                } 
                else if (event.key.keysym.sym == SDLK_s) {
                    direction = -2;
                }

            }

        }

        player0.move(direction);
        for (Entity &e : player0.getVector()) {
            window.render(e);
        }

    

        if (player0.getPos().x == apple.getPos().x && player0.getPos().y == apple.getPos().y) {
            score++;
            rand1 = utils::genRandomNum_width_version();
            rand2 = utils::genRandomNum_height_version();
            apple.getPos().x = rand1;
            apple.getPos().y = rand2;
            player0.grow(snake_body_texture);


            char* charptr  = utils::integer_to_charptr(score);
            score_text_color = {255,255,255};
            score_textsize = 40;
            score_tex = window.loadFontTexture(score_font , score_text_color, charptr);
            score_text = Text(MyVector2f(700, 0), score_tex, score_font, charptr);

            delete[] charptr;
            charptr = nullptr;
        }

        for (int i = 1 ; i < player0.getVector().size() ; i++) {
            if (player0.getVector().at(i).getPos() == player0.getPos())
                gameisrunning = false;
        }
    // pause logic    
    //       if(!gameisrunning) {
    //             while(SDL_WaitEvent(&event)) {
    //                 if (event.type == SDL_QUIT) 
    //                 {

    //                 } 

    //                 else if (SDL_WaitEvent(&event)) 
    //                 {
    //                     gameisrunning = true;
    //                     score = 0;
    //                     for (unsigned int i = 1 ; i < player0.getVector().size() ; i++) {
    //                         player0.getVector().pop_back();
    //                     }
    //                     player0.getPos() = initial_position;
    //                     player0.setDirection(initial_direction);
    //                     for (int i = 0 ; i < initial_length ; i++) {
    //                     player0.grow(snake_body_texture);
    //                  }   
    //         }   
    //     }

    // } 
    
 
        window.display();
        window.clear();
    }






    window.CleanUp();


    
    return 0;
}