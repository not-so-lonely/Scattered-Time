#include "platformer.h"
#include "raylib.h"
#include "raymath.h"
#include "assets.h"
#include <string>




/*
                                             ┌───────────┬────────────────────────────────┐
                                             │           │    ┌───────┐                   │                                                                       ┌──────────────────────────────────────────────┐
                                             │   sun     │    │  orb  │                   │                                                                       │                                              │
                                             │           │    │       │                   │                                                                       │                                      orb     │
                                             │           │   ─┴───────┴─────────          │                                                                       │     ────────────────┐               ┌───     │
                                             ├───────────┘                                │                                                                       │                    spiiiiiiiiiiiiiiikes      │
                                             │                                            │                                                                       ├──                   └───────────────┘        │
                                             │                                    ──────  │                                                                       │                         ┌───────────────────┐│
                                             │                                            │                                                                       │                         │                   ││
                                             │                  ┌───────────────          │                                                                       │     ─────────┐          │deco. window bg    ││
                                             │                  │                         │                                                                       │              │          │                   ││
                                             │      ────────────┘   ┌───┐                 │                                                                       │              ├─────     └───────────────────┘│
                                             │                      │tur│         ────────┤                                                                       │              │                               │
                                             │                      └───┘                 │                                                                       │              └───────────────────────        │
                                             ├──────                                      │                                                                       │                                              │
                                             │                                            │                                                                       │                                              │
                                             │                      ┌───┐                 │                                                                       ├────                                    ──────┤
                                             │       ───────────────┤tur├────────────     │                                                                       │                                              │
                                             │                      └───┘                 │                                                                       │                                              │
                                             │                                            │                                                                       │        ┌────────┐ ◄────────────────────────► │
                                             │                                        ────┤                                                                       │        │       spiiiiiiiiiiiiiiiiiiiiiiiiiiiikes
                                             │                ┌───┐       ┌───┐           │                                                                       │   ─────┘        └────────────────────────────┤
                                             ├───     ◄──────►│tur│ ───── │tur│◄───────►  │                                                                       │                                              │
                                             │                └───┘       └───┘           │                                                                       │                                              │
                                             │                                            │                                                                       ├──────────┐             ┌─────────┐           │
                                             │    ────                                    │                                                                       │         spiiiiiiiiiiiiikes       │           │
                                             │               TOP ROOM (ROOF)              │                                                                       │          └─────────────┘         │           │
                                             │             ──────────────────             │                                                                       │        BULLET HELL ROOM          └────────   │
                                             │                                            ├──┬───┐                                                        ┌──────►│                                              │
                                             │                                            │  │   │                                                        │       │                                             ─┤
                                             │                                            │  │   │                                                        │       │                                              │
                                             └────────────────────────────────────────────┴──┘   │                                                        │       └─────────────             ────────┐       ┌───┘
              END                                                                                │                                                        │                   spiiiiiiiiiiiiikes    spiiiiiiikes
┌────────────────────────────────────┐      ┌──────────────────────────────────────────────┐     │           ┌──────────────────────────────────────────┐ │                    └─────────────┘       └───────┘
│                                    │      │                                              │     │           │                                          │ │
│                                    │      │                                              │     │           │                                          │ │
│  ┌─────┐        ┌─────┐            │      │                                              │     │           │                                          │ │
│  │     │        │     │            │      │                                              │     └───────────┤                                          ├─┘
│  │     │        │     │            │      │                                              │                 │                                          │
│  └─────┘        └─────┘            │      │             START                            │                 ├─────────                      ───────────┤
│         ┌───────┐                  │      │                                              │                 │              CHOOSE ROOM                 │
│         │       │                  │      │                                              │                 │                                          │
│         │       │                  │      │                                              │                 │                                          │
│         │       │                  │◄─────┤                                              ├───────────────► │                                          ├───┐
│         │       │                  │      │                                              │                 └──────────────────────────────────────────┘   │
│         │       │                  │      │                                              │                                                                │
│         │       │                  │      │                                              │                                                                │
└─────────┴───────┴──────────────────┘      └──────────────────────────────────────────────┘                                                                │
                                                                                                                                                            │  ┌─────────────────────────────────────────────────┐
                                                                                                                                                            │  │                                                 │
                                                                                                                                                            │  │                                                 │
                                                                                                                                                            └─►│                                                 │
                                                                                                                                                               ├────────────────────┐              ┌──────       │
                                                                                                                                                               │     UNDERWATER    corrrrrrrrrrrrrrals           │
                                                                                                                                                               │                    └──────────────┘             │
                                                                                                                                                               │                                                 │
                                                                                                                                                               │                     ▲                 ┌─────────┤
                                                                                                                                                               │                     │                 │         │
                                                                                                                                                               │                   ┌─┴─┐               │         │
                                                                                                                                                               │       ────────────┤   ├───────────────┘    ─────┤
                                                                                                                                                               │                   └─┬─┘                         │
                                                                                                                                                               ├───               medusa                         │
                                                                                                                                                               │                     │                 ┌─────    │
                                                                                                                                                               │                     │                 │         │
                                                                                                                                                               ├──────┬──────────┐   │  ┌─┐            │         │
                                                                                                                                                               │      │          │   ▼  │ │            │    ─────┤
                                                                                                                                                               │vortex│          └──────┘ └───────     │         │
                                                                                                                                                               ├──────┘                                │         │
                                                                                                                                                               │                                       ├─────    │
                                                                                                                                                               │             ──────────────────────────┘         │
                                                                                                                                                               │                                                 │
                                                                                                                                                               │                                                 │
                                                                                                                                                               └─────────────────────────────────────────────────┘
 */

//mainhero drawing (w/out AM)

typedef enum GameScreen { LOGO = 0, TITLE, GAMEPLAY, ENDING } GameScreen;

#define FRAME_SPEED 8
#define FRAME_COUNT 4


int main() {
    //initialazing windows W and H and window itself
    const int sW = 800;
    const int sH = 600;

    InitWindow(sW, sH, "Scatterred Time 0.21");
    GameScreen currentScreen = LOGO;

    //all the parametres section
    const int pUS = 64; //platform universal size measure
    const int pDW = 1024;
    const int pDH = 256;

    //moving eyes init from the ending room !!DONT TOUCH!!
    Vector2 scleraLeftPosition = { GetScreenWidth()/2.0f - 300.0f, GetScreenHeight()/2.0f - 100.0f };
    Vector2 scleraRightPosition = { GetScreenWidth()/2.0f + 100.0f, GetScreenHeight()/2.0f - 100.0f };
    float scleraRadius = pUS+16;

    Vector2 irisLeftPosition = { GetScreenWidth()/2.0f - 100.0f, GetScreenHeight()/2.0f - 100.0f };
    Vector2 irisRightPosition = { GetScreenWidth()/2.0f + 100.0f, GetScreenHeight()/2.0f - 100.0f };
    float irisRadius = pUS-16;
    float angle = 0.0f;
    float dx = 0.0f, dy = 0.0f, dxx = 0.0f, dyy = 0.0f;
    //*probably need to be fixed+hardcoded for not to go to random coords +maybe some textures


    //PLAYER AND ENVITEMS (PLATFORMS) 
    Player player = { 0 };
    player.position = (Vector2){pDW*4+pUS, pDH*2};//{ pDW*2+pDW/2, pDH+128-32 };
    player.speed = 0;
    player.canJump = false;
    player.safepos = (Vector2){ player.position.x, pDH*2-pUS/2};
    player.isDead = false;
    player.standingOn = -1;
    TimeState time = { 1.0f, 1.0f, 0.0 };


    //ASSET MANAGER (TEXTURES, SOUNDS ETC)
    AssetManager assets = { 0 };
    int wallId  = AssetLoad(&assets, "resources/brickswide.png");
    Texture2D texture = LoadTexture("resources/SLEEPER-Sheet.png");
    Texture2D logo = LoadTexture("resources/mrenju.png");
    Texture2D bg = LoadTexture("resources/bg.png");
    Texture2D platf = LoadTexture("rsources/walls.png");
    Texture2D cloud = LoadTexture("resources/cloud.png");
    Texture2D bg2 = LoadTexture("resources/dithered-image.png");

    Rectangle frameRec = { 0.0f, 0.0f, (float)texture.width/4, (float)texture.height };
    int currentFrame = 0;

    int framesCounter = 0;
    int framesSpeed = FRAME_SPEED;
    bool facingLeft = false;

    //TODO: Scale all platform widths and heights to 64*n to apply textures accurately
    EnvItem envItems[] = {
        //WALLS----------------------------------------
        //ending room
        {{ 0, pDH*2, pDW, pDH }, 1, GRAY, false, false  }, //bottom platf
        {{ 0, -pDH, pDW, pDH}, 1, GRAY, false, false }, //top
        {{ -pDH, -pDH, pDH, pDW}, 1, GRAY, false, false }, //left wall
        {{ pDW, -pDH, pDH, pDW}, 1, GRAY, false, false }, //right wall

        //main room
        {{pDW*2,pDH*2,pDW,pDH},1,GRAY,false, false}, //the floor 
        {{pDW*2,-pDH,pDW,pDH},1,GRAY,false, false}, //roof
        {{ pDW*2-pDH, -pDH, pDH, pDW}, 1, GRAY, false, false }, //left wall
        {{ pDW*2+pDW, -pDH, pDH, pDW}, 1, GRAY, false, false }, //right wall

        //switch room
        {{pDW*4,-pDH,pDW,pDH}, 1, GRAY, false, false}, //roof
        {{pDW*4,pDH*2,pDW,pDH}, 1, GRAY, false, false}, //floor
        {{ pDW*4-pDH, -pDH, pDH, pDW}, 1, GRAY, false, false }, //left wall
        {{ pDW*4+pDW, -pDH, pDH, pDW}, 1, GRAY, false, false }, //right wall

        //"bullet" room - add more height
        {{pDW*6,pDH*2,pDW,pDH},1,GRAY,false, false}, //the floor 
        {{pDW*6,-pDW-pDH,pDW,pDH},1,GRAY,false, false}, //roof
        {{pDW*6-pDH, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //left wall
        {{pDW*6+pDW, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //right wall

        //"top" room - add more height
        {{pDW*8,pDH*2,pDW,pDH},1,GRAY,false, false}, //the floor 
        {{pDW*8,-pDW-pDH,pDW,pDH},1,GRAY,false, false}, //roof
        {{pDW*8-pDH, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //left wall
        {{pDW*8+pDW, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //right wall

        //"underwater" room
        {{pDW*10,pDH*2,pDW,pDH},1,GRAY, false, false}, //the floor 
        {{pDW*10,-pDW-pDH,pDW,pDH},1,GRAY, false, false}, //roof
        {{pDW*10-pDH, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //left wall
        {{pDW*10+pDW, -pDH-pDW, pDH, pDW*2}, 1, GRAY, false, false }, //right wall

        //BACKGROUND---------------------------------------
        {{ 0, 0, pDW, pDH*2}, 0, DARKGRAY, false, false},
        {{pDW*2,0, pDW, pDH*2},0,DARKGRAY,false, false}, //bg main room
         //bg ending room
        {{pDW*4,0, pDW, pDH*2}, 0, DARKBROWN, false, false}, //bg switch room
        {{pDW*10,-pDW, pDW, pDH*6},0,DARKBLUE, false, false}, //bg underwater
        {{pDW*8,-pDW, pDW, pDH*6},0,DARKPURPLE,false, false}, //bg toproom
        {{pDW*6,-pDW, pDW, pDH*6},0,DARKGREEN,false, false}, //bg spikeroom

        //DOORS----------------------------------------------
        {{ pDW*10-pUS, -pDW, pUS, pUS*2}, 1, BLACK, false, false }, //door to l from underwater
        {{ pDW*6-pUS, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to l from bullet room
        {{ pDW*2-pUS, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to l from main room
        {{ pDW*3, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to r from main room
        {{ pDW, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to r from ending room
        {{ pDW*9, pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to r from top room

        //switch room doors
        //low doors
        {{ pDW*4-pUS, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to l to main room
        {{ pDW*5, pDW-pDH*2-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to r to underwater
        // up doors
        {{ pDW*4-pUS, pDH-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to l to toproom
        {{ pDW*5, pDH-pUS*2, pUS, pUS*2}, 1, BLACK, false, false }, //door to r to spikeroom



        //PLATFORMS--------------------------------------------
        //switch room
        {{pDW*4,pDH, pDH*2-pUS*3, pUS/4}, 1, GRAY, false, false},
        {{pDW*5-pDH,pDH, pDH, pUS/4}, 1, GRAY, false, false},
        {{pDW*4+pDW/2-pUS*2,pDH+pDH/2, pUS*4, pUS/4}, 1, GRAY, false, false},
        {{pDW*4+pDW/2-pUS,pDH+pDH/2, pUS, pUS/4}, 1, GRAY, false, false},
        {{pDW*4+pDW/2,pDH, pUS, pUS/4}, 1, GRAY, false, false},


        //spikeroom
        {{ pDW*6+pDH, pDH*2-pUS-pUS/2, pUS+pUS/2, pUS+pUS/2}, 1, GRAY, false, false }, //start platf
        {{ pDW*6+pDH+pUS+pUS/2+pUS*5, pDH*2-pUS, pUS, pUS}, 1, GRAY, false, false },
        {{ pDW*7-pDH, pDH+pUS, pDH/2, pUS/4}, 1, GRAY, false, false },
        {{ pDW*7-pDH, pDH+pUS-pDH/2, pUS/4, pDH/2}, 1, GRAY, false, false },
        {{ pDW*7-pDH/4, pDH*2-pUS, pDH/4, pUS}, 1, GRAY, false, false },
        {{ pDW*6+pDH+pUS*5+pUS, pDH-pUS, pUS*2, pUS/4}, 1, GRAY, false, false },
        {{ pDW*6+pDH/2-pUS*2, 0+pUS, pDH*2+pDH/2, pUS}, 1, GRAY, false, false },
        
        //underwater
        {{ pDW*10, -pDW+pUS*2, pDH, pUS*2+8}, 1, GRAY, false, false }, //start platf
        {{ pDW*11-pDH*2-pDH/2-16, -pDW+pUS*2, 16, pUS/2}, 1, GRAY, false, false },
        {{ pDW*11-pDH*2-pDH/2, -pDW+pUS*2, pDH*2, pUS/4}, 1, GRAY, false, false }, //top right platf
        {{ pDW*10+pDH, -pDW+pUS*2+pUS/2,/*-1024+128+8  (+16 =-904)*/ pDH/2+2, pUS*2+8-pUS/2}, 1, GRAY, false, false }, // rect for danger top
        {{ pDW*11-pDH, -pDW+pUS*2+pDH/2, pDH, pUS/4}, 1, GRAY, false, false }, //mid-top right platf
        {{ pDW*11-pDH, -pDW+pUS*2+pDH/2, pUS/4, pDH/2}, 1, GRAY, false, false }, //mid-top vertical right platf
        {{ pDW*11-pDH-pDH/2, -pDW+pUS*2+pDH, pDH/2+pUS/4, pUS/4}, 1, GRAY, false, false }, //midmid-top right platf
        {{ pDW*11-pDH-pDH/2, -pDW+pUS*2+pDH, pUS/4, pDH/2+pUS/4}, 1, GRAY, false, false }, //midmid-top vertical right platf
        {{ pDW*10+pDH/2, -pDW+pDH*2, pDH/2+pUS/4, pUS/4}, 1, GRAY, false, false }, //mid mid platf
        {{ pDW*10+pDH+pDH/2, -pDW+pDH*2 /*-1024+512*/, pDH+pUS/4, pUS/4}, 1, GRAY, false, false }, //mid midright platf
        {{ pDW*10, -pDW+pDH*2+pUS/2+pUS, pUS, pUS/4}, 1, GRAY, false, false }, //midmid midleft platf
        {{ pDW*10, -pDW+pDH*2+pUS*2+pUS /*-1024+512+128+64*/, pDH+pUS/4, pUS/4}, 1, GRAY, false, false }, //midmid midleft platf
        {{ pDW*10+pDH, -pDW+pDH*2+pUS*2+pUS+1, pDH/2+2, pUS*2+8}, 1, GRAY, false, false }, // rect for danger mi
        {{ pDW*10+pDH*2-pUS*2, -pDW+pDH*2+pUS*2+pUS, pDH+pUS/4, pUS/4}, 1, GRAY, false, false }, //midmid midleft platf
        {{ pDW*11-pDH, -pDW+pUS*2+pDH+pDH/2, pUS/4, pDH*3+pDH/2}, 1, GRAY, false, false }, //bi vertical
        {{ pDW*11-pDH, -pDW+pUS*2+pDH+pDH/2, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH-pDH/2, -pDW+pDH*3+pUS*2-pUS/2, pDH/2, pUS/4}, 1, GRAY, false, false }, //midmid-bot hor platform
        {{ pDW*11-pDH-pDH/2, -pDW+pUS*2+pDH*3-pUS/2, pUS/4, pDH/2+pUS/4}, 1, GRAY, false, false }, //midmid-bot vertial platf
        {{ pDW*10+pDH/2, -16, pDH*2+16, pUS/4}, 1, GRAY, false, false }, //midmid-bot hor platform
        {{ pDW*10+pUS/4+pUS*4,pUS*2, pUS*2, pUS/4}, 1, GRAY, true, { pDW*10+pUS/4+pUS*4, pUS*2 }, { pUS*6, 0 } , pUS*4, 1, false }, //midmid-bot hor platform
        {{ pDW*11-pDH*2, pUS*5+pUS/2+16, pDH+pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH/2, pUS*3+pUS/2+16, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH, pUS+pUS/2+16, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH/2, -pUS+pUS/2+16, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH, -pUS*3+pUS/2, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH/2, -pUS*5+pUS/2, pDH/2, pUS/4}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH/4, -pUS*7+pUS/2, pDH/4, pUS*2}, 1, GRAY, false, false }, //
        {{ pDW*11-pDH/2, -pUS*11+pUS/2+32, pDH/2, pUS/4}, 1, GRAY, false, false }, //
    
        //top room
        {{pDW*8+pDH/2+pDH*3/4,pDH+pUS*2,pDH+pDH/2,pUS/4},1,GRAY,false, false}, // 
        {{pDW*8+pDH/2,pDH,pDH/2,pUS/4},1,GRAY,false, false}, //
        {{pDW*8,pDH-pUS-pUS/2,pDH/2,pUS/4},1,GRAY,false, false}, // 
        {{pDW*8+pDH*2,pUS,pDH/2,pUS/4},1,GRAY,true, {pDW*8+pDH,pDH-pUS*3},  {pUS*8, 0.0f}, pUS*2, 1, false}, // 
        {{pDW*8+pDH*3,pUS,pDH/2,pUS/4},1,GRAY,true, {pDW*8+pDH*3,pDH-pUS*3},  {pUS*8, 0.0f}, pUS*2, 1, false}, //
        {{pDW*9-pUS-pUS/2,-pUS,pUS+pUS/2,pUS/4},1,GRAY,false, false}, // 
        {{pDW*8+pUS*3,-pUS*3,pDH*2+pDH/2,pUS/4},1,GRAY,false, false}, //
        {{pDW*8,-pUS*5,pDH/2,pUS/4},1,GRAY,false, false}, //
        {{pDW*8+pUS*3,-pUS*7,(pDH*2+pDH/2)/2+16,pUS/4},1,GRAY,false, false}, //
        {{pDW*8+pUS*3+pDH+pDH/4,-pUS*9,pUS/4,pUS*2},1,GRAY,false, false}, //
        {{pDW*8+pUS*3+pDH+pDH/4,-pUS*9,pDH,pUS/4},1,GRAY,false, false}, //
        
        
        //dangers TR
        {{ pDW*8+pDH*2+pUS/2, pUS/2, pUS, pUS}, 0, RED, false, {0.0f, 0.0f},  {0.0f, 0.0f}, 0.0f, 0, true }, //danger mid
        {{ pDW*8+pDH*2, -pUS*4, pUS, pUS}, 0, RED, true, {pDW*8+pDH*2, -pUS*4},  {pUS*6, 0.0f}, pUS*4, 1, true }, //danger mid
        //dangers SR
        {{ pDW*6+pDH+pUS+pUS/2, pDH*2-pUS/2, pUS*5, pUS/2}, 1, RED, false, {0.0f, 0.0f},  {0.0f, 0.0f}, 0.0f, 0, true },
        //dangers UW
        {{ pDW*10+pDH, -pDW+pUS*2+pUS/4, pDH/2-pUS/4, pUS*2-pUS/4}, 0, RED, false, {0.0f, 0.0f},  {0.0f, 0.0f}, 0.0f, 0,  true}, //danger top
        {{ pDW*10+pDH+16, -pDW+pUS*2+8+pUS*2+8+pDH-16-pUS, pUS*2-16, pUS+16}, 0, RED, false, {pDW*10+pDH, -pDW+pUS*2+8}, {0, 0} , 0, 1, true }, //danger midtop
        {{ pDW*10+pDH+8, -pDW+pDH*2+pUS*2+pUS, pDH/2-pUS/4, pUS*2}, 0, RED, false, {0.0f, 0.0f},  {0.0f, 0.0f}, 0.0f, 0, true }, //danger mid
        {{ pDW*10, pUS*2+pUS/2, pDH*2+16+pUS*2, pUS/4}, 0, RED, false, {0.0f, 0.0f},  {0.0f, 0.0f}, 0.0f, 0, true }, //long danger bot


        //OTHERS
        {{ GetScreenWidth()/2.0f - 200.0f, pDH, 200, pDH}, 0, DARKGRAY, false,false }, //door

        //ORBS
        {{ pDW*11-pDH/2+pDH/8, -pUS*12+pUS/2+32, pDH/4, pDH/4}, 0, GOLD, false, false }, // orb underwater
        {{pDW*8+pUS*3+pDH+pDH/2,-pUS*9-pUS,pUS,pUS},0,GOLD,false, false}, //orb tooproom
        {{ pDW*6+pDH/2, 0, pUS, pUS}, 0, GOLD, false, false },
        
    
    };
    int envItemsLength = sizeof(envItems)/sizeof(envItems[0]);

    //LOADING TEXTURES
    //envItems[6].texture  = AssetGet(&assets, wallId);

    //CAMERA - !!DONT TOUCH!!
    Camera2D camera = { 0 };
    camera.target = (Vector2){ player.position.x + 20.0f, player.position.y - 60.0f };
    camera.offset = (Vector2){ GetRenderWidth()/2.0f, GetRenderHeight()/2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.4f;

    //game target fps
    SetTargetFPS(60);

    int orb_count = 0;
    bool is_SWT = false;
    bool is_RTT = false;
    bool is_SRT = false;
    //MAIN GAME LOOP
    while (!WindowShouldClose()) {
        switch (currentScreen) {
            case LOGO:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    currentScreen = GAMEPLAY;
                }
            } break;
            case GAMEPLAY:
            {

            
        //making player state update
        float deltaTime = GetFrameTime();
        UpdateTimeScale(&time, deltaTime);

        if (deltaTime > 0.05f) deltaTime = 0.05f;

        float scaledDelta = deltaTime * time.scale;

        UpdateMovingPlatforms(&player, envItems, envItemsLength, scaledDelta);
        UpdatePlayer(&player, envItems, envItemsLength, deltaTime);
        
        //respawning player after death
        if (player.isDead && IsKeyPressed(KEY_R)) {
            RespawnPlayer(&player);
        }

        //binding camera to player
        camera.target = (Vector2){ player.position.x + 20.0f, player.position.y - pUS };
        
        bool movingLeft  = IsKeyDown(KEY_LEFT);
        bool movingRight = IsKeyDown(KEY_RIGHT);

        if (movingLeft || movingRight)
        {
            if (movingRight) facingLeft = false;
            if (movingLeft)  facingLeft = true;

            framesCounter++;
            if (framesCounter >= (60 / framesSpeed))
            {
                framesCounter = 0;
                currentFrame  = (currentFrame + 1) % FRAME_COUNT;
                frameRec.x    = (float)currentFrame * frameRec.width;
            }
        }
        else
        {
            currentFrame  = 0;
            framesCounter = 0;
            frameRec.x    = 0.0f;
        }
        

        //checking
        Rectangle playerRect = { player.position.x - kPlayerWidth/2.0f,
                                         player.position.y - kPlayerHeight,
                                         kPlayerWidth, kPlayerHeight };
        if (!is_SRT && CheckCollisionRecs(playerRect, envItems[envItemsLength-1].rect)) {
            orb_count++;
            is_SRT = true;
        }
        if (!is_RTT && CheckCollisionRecs(playerRect, envItems[envItemsLength-2].rect)) {
            orb_count++;
            is_RTT = true;
        }
        if (!is_SWT && CheckCollisionRecs(playerRect, envItems[envItemsLength-3].rect)) {
            orb_count++;
            is_SWT = true;
        }
        if (orb_count==3 && CheckCollisionRecs(playerRect, envItems[envItemsLength-4].rect)) {
            currentScreen = LOGO;
        }
        //TRACKING EYES !!DONT TOUCH AT ALL!!
        irisLeftPosition = player.position;
        irisRightPosition = player.position;

        // Check not inside the left eye sclera
        if (!CheckCollisionPointCircle(irisLeftPosition, scleraLeftPosition, scleraRadius - irisRadius))
        {
            dx = irisLeftPosition.x - scleraLeftPosition.x;
            dy = irisLeftPosition.y - scleraLeftPosition.y;

            angle = atan2f(dy, dx);

            dxx = (scleraRadius - irisRadius)*cosf(angle);
            dyy = (scleraRadius - irisRadius)*sinf(angle);

            irisLeftPosition.x = scleraLeftPosition.x + dxx;
            irisLeftPosition.y = scleraLeftPosition.y + dyy;
        }

        // Check not inside the right eye sclera
        if (!CheckCollisionPointCircle(irisRightPosition, scleraRightPosition, scleraRadius - irisRadius))
        {
            dx = irisRightPosition.x - scleraRightPosition.x;
            dy = irisRightPosition.y - scleraRightPosition.y;

            angle = atan2f(dy, dx);

            dxx = (scleraRadius - irisRadius)*cosf(angle);
            dyy = (scleraRadius - irisRadius)*sinf(angle);

            irisRightPosition.x = scleraRightPosition.x + dxx;
            irisRightPosition.y = scleraRightPosition.y + dyy;
        }

        if (!player.isDead) {
            //Room-transition (maybe rework)
            //from tracking eyes room to main room and vice versa
            if (player.position.x > pDW-pUS/2 && player.position.x <= pDW && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*2+pUS;
                player.safepos.x = pDW*2+pUS;
                player.safepos.y = pDH*2-pUS/2;
            }
            if (player.position.x >= pDW*2 && player.position.x < pDW*2+pUS/2 && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW-pUS;
                player.safepos.x = pDW-pUS;
                player.safepos.y = pDH*2-pUS/2;
            }
            //from main to choose
            if (player.position.x > pDW*3-pUS/2 && player.position.x < pDW*3 && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*4+pUS;
                player.safepos.x = pDW*4+pUS;
                player.safepos.y = pDH*2-pUS/2;
            }
            if (player.position.x > pDW*4 && player.position.x < pDW*4+pUS/2 && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*3-pUS;
                player.safepos.x = pDW*3-pUS;
                player.safepos.y = pDH*2-pUS/2;
            }
            //from choose to underwater
            if (player.position.x > pDW*5-pUS/2 && player.position.x < pDW*5 && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*10+pUS;
                player.safepos.x = pDW*10+pUS;
                player.safepos.y = -pDW+pUS*2;
                player.position.y = player.safepos.y;
            }
            if (player.position.x > pDW*10 && player.position.x < pDW*10+pUS/2 && player.position.y < -pDW+pUS*2+pUS/4 && player.position.y >= -pDW) {
                player.position.x = pDW*5-pUS;
                player.safepos.x = pDW*5-pUS;
                player.safepos.y = pDH*2-pUS/2;
                player.position.y = player.safepos.y;
            }
            //from choose to bullet
            if (player.position.x > pDW*5-pUS/2 && player.position.x < pDW*5 && player.position.y > pDH-pUS*2 && player.position.y <= pDH) {
                player.position.x = pDW*6+pUS;
                player.safepos.x = pDW*6+pUS;
                player.safepos.y = pDH*2;
                player.position.y = player.safepos.y;
            }
            if (player.position.x > pDW*6 && player.position.x < pDW*6+pUS/2 && player.position.y > pDH+pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*5-pUS;
                player.safepos.x = pDW*5-pUS;
                //player.safepos.y = pDH*2-pUS/2;
                player.position.y = pDH;// - pUS/2;
                player.safepos.y = pDH;// - pUS/2;
            }
            //from choose to top
            if (player.position.x > pDW*4 && player.position.x < pDW*4+pUS/2 && player.position.y > pDH-pUS*2 && player.position.y <= pDH) {
                player.position.x = pDW*9-pUS;
                player.safepos.x = pDW*9-pUS;
                //player.safepos.y = pDH*2-pUS/2;
                player.position.y = pDH*2;// - pUS/2;
                player.safepos.y = pDH*2;// - pUS/2;
            }
            if (player.position.x > pDW*9-pUS/2 && player.position.x < pDW*9 && player.position.y > pDH*2-pUS*2 && player.position.y <= pDH*2) {
                player.position.x = pDW*4+pUS;
                player.safepos.x = pDW*4+pUS;
                player.safepos.y = pDH;
                player.position.y = player.safepos.y;
            }
            //for future: rework safepos into UpdatePlayerSafepos() function
            
        }
        } break;
        default: break;
        }

        //START OF DRAWING OF GAME 
        BeginDrawing();
            //color of background:
            ClearBackground(LIGHTGRAY); 
            switch (currentScreen) 
            {
                case LOGO:
                {
                    DrawTexturePro(logo, { 0.0f, 0.0f, (float)logo.width, (float)logo.height}, {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()}, { 0.0f, 0.0f }, 0.0f, WHITE);
                } break;
                case GAMEPLAY:
                {

                
            

            //starting camera
            BeginMode2D(camera);
                //drawing all the envItems platforms
                //DrawTexturePro(bg, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[25].rect.x, envItems[25].rect.y, (float)envItems[25].rect.width, (float)envItems[25].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
                //DrawTexturePro(bg, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[26].rect.x, envItems[26].rect.y, (float)envItems[26].rect.width, (float)envItems[26].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);

                for (int i = 0; i < envItemsLength; i++){
                    if (i==24) { DrawTexturePro(bg2, { 0.0f, 0.0f, 1024.0f, 512.0f}, {envItems[i].rect.x, envItems[i].rect.y, (float)envItems[i].rect.width, (float)envItems[i].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
                        continue;}
                    if (i>24 && i<=29) { 
                        DrawTexturePro(bg, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[i].rect.x, envItems[i].rect.y, (float)envItems[i].rect.width, (float)envItems[i].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
                        continue;}
                    
                        if (i>=0 && i<=23 || i>=40 && i<=79) {
                        envItems[i].color = BLACK;
                        }
                        if (i>=30 && i<=39) {
                        envItems[i].color = DARKGRAY;
                        }
                    if (i>=80 && i<=90){
                        DrawTexturePro(cloud, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[i].rect.x, envItems[i].rect.y, (float)envItems[i].rect.width, (float)envItems[i].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
                        continue;
                    }
                    
                        EnvItem *e = &envItems[i];
                    if (e->texture) {
                        Rectangle src = { 0.0f, 0.0f,
                                        (float)e->texture->width,
                                        (float)e->texture->height };
                        DrawTexturePro(*e->texture, src, e->rect,
                                      (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
                    } else {
                        DrawRectangleRec(e->rect, e->color);
                    }                                         
                }

              //  DrawTexturePro(bg, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[25].rect.x, envItems[25].rect.y, (float)envItems[25].rect.width, (float)envItems[25].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
                ///DrawTexturePro(bg, { 0.0f, 0.0f, (float)bg.width, (float)bg.height}, {envItems[26].rect.x, envItems[26].rect.y, (float)envItems[26].rect.width, (float)envItems[26].rect.height}, { 0.0f, 0.0f }, 0.0f, WHITE);
               
                //24-29
                DrawText("Roof", pDW*4+pUS, pUS*2, 60, BLACK);
                DrawText("Prison", pDW*5-pUS*4, pUS*2, 60, BLACK);
                DrawText("Sewer", pDW*5-pUS*4, pUS*2+pDH, 60, BLACK);
                //TRACKING EYES !!DONT TOUCH!!
                DrawCircleV(scleraLeftPosition, scleraRadius, LIGHTGRAY);
                DrawCircleV(irisLeftPosition, irisRadius, BROWN);
                DrawCircleV(irisLeftPosition, pUS/2, BLACK);

                DrawCircleV(scleraRightPosition, scleraRadius, LIGHTGRAY);
                DrawCircleV(irisRightPosition, irisRadius, DARKGREEN);
                DrawCircleV(irisRightPosition, pUS/2, BLACK);
  

                //creating and drawing the player box (just to be visible, prob will need a texture)
                if (!player.isDead) {
                    //DrawRectangleRec(playerRect, RED);
                    DrawCircleV(player.position, 5.0f, GOLD);
                    Rectangle dst = {
                        player.position.x - 64.0f,
                        player.position.y - 96.0f,
                        128.0f,
                        96.0f,
                    };
                    Rectangle src = frameRec;
                    if (facingLeft)
                    {
                        src.x     = frameRec.x + frameRec.width;
                        src.width = -frameRec.width;
                    }
                DrawTexturePro(texture, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
                }
                
                
            EndMode2D();

            if (time.scale < 0.99f) {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                Fade(BLUE, 0.10f * (1.0f - time.scale)));
            } else if (time.scale > 1.01f) {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                Fade(ORANGE, 0.06f * (time.scale - 1.0f)));
            }

            const char *timeStr = TextFormat("TIME x%.2f", time.scale);
            DrawText(timeStr, 10, 10, 20, (time.scale < 1.0f) ? BLUE :
                                          (time.scale > 1.0f) ? ORANGE : DARKGRAY);
            
            
            
            
             const char *texter = TextFormat("ORBS: %i", orb_count);
            DrawText(texter, 700, 20, 20, GOLD);
            if (player.isDead)
            {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.35f));

                const char *deathText = "YOU DIED";
                const int deathFontSize = 80;
                int deathTextWidth = MeasureText(deathText, deathFontSize);
                DrawText(deathText,
                         (GetScreenWidth() - deathTextWidth) / 2,
                         GetScreenHeight() / 2 - 100,
                         deathFontSize, MAROON);

                const char *hintText = "R - respawn";
                const int hintFontSize = 24;
                int hintTextWidth = MeasureText(hintText, hintFontSize);
                DrawText(hintText,
                         (GetScreenWidth() - hintTextWidth) / 2,
                         GetScreenHeight() / 2 + 10,
                         hintFontSize, WHITE);
            }
            } break;
            default: break;
            }
        EndDrawing();  
    }


    //necessary - UNLOAD ALL THE TEXTURES
    AssetUnloadAll(&assets);
    UnloadTexture(texture);


    //closing window !!DONT TOUCH!!
    CloseWindow();

    return 0;
}