#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "../include/game.h"
#include"../include/marioMovement.h"
#include"../include/rendering.h"
#include"../include/constants.h"
#include"../include/animation.h"
#include "../include/collision.h"
#include "../include/enemy.h"
#include "../include/mario.h"
#include "../include/power.h"
#include"../include/tiles.h"
#include "../include/enemyData.h"
#include "../include/levelEditor.h"
void runGame(Player *mario,SDL_Renderer *renderer,const bool *keyboardState,SDL_Texture *windowTexture,SDL_Window *window);
void renderToWindow(SDL_Renderer *renderer,SDL_Texture *windowTexture,SDL_Window *window);
const int targetFps = 60;
const Uint64 DELAY = 1000000000/*1e+9*/ / targetFps;
int main(int argc, char* argv[]){
    //for -W options
    (void)argc;
    (void)argv;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;
    Player mario={
        .lives=3,
        .animationState=0,
        .x=10,
        .y=height-48,
        .w=16,
        .h=16,
        .score = 8032,
        .coins = 97,
        .pallete=PALLETE_MARIO,
        .xSpeed=0,
        .ySpeed=0,
        .mirrored=false,
        .isBig=false,
        .invincible=0,
        .starTimer=0,
        .stompTimer=0,
        .hasFire=false,
        .grounded=false,
        .crouched=false,
        .gravityIndex=-1,
    };

    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_EVENTS);
    SDL_CreateWindowAndRenderer("Mario", width*4, height*4, SDL_WINDOW_MOUSE_CAPTURE|SDL_WINDOW_RESIZABLE, &window, &renderer);
    //SDL_WINDOW_FULLSCREEN_DESKTOP
    if(renderer==NULL||window==NULL){
        SDL_Log("err SDL_CreateWindowAndRenderer: %s",SDL_GetError());
        return 1;
    }
    SDL_Texture *windowTexture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,width,height);
    SDL_SetRenderTarget(renderer,windowTexture);
    SDL_SetTextureScaleMode(windowTexture,SDL_SCALEMODE_PIXELART);
    SDL_GetBasePath();
    initLevelTiles();
    initRenderer(renderer);
    InitGameState();
    initPlayerScorePointer(&mario);
    initEnemyArray();
    bool running=true;
    Uint64 startTicks;
    Uint64 ticksElapsed;
    const bool *keyboardState = SDL_GetKeyboardState(NULL);
    //loadLevel(1,1);
    loadmap();
    //mapToLevelData();now needs path not just global world level state
    //loadLevel(0,0);
    //loadLevel(55,0);
    char *levelPath = SDL_malloc(PATHLEN);
    SDL_snprintf(levelPath,PATHLEN,"%slevels/1-1-real.txt",SDL_GetBasePath());
    loadLevelFile(levelPath);
    SDL_free(levelPath);

    marioPowerUp(&mario);
    bool spinLock=false;
    while (running) {
        bool wheelEvent=false;
        //startTicks=SDL_GetTicks();
        startTicks=SDL_GetTicksNS();
        while(SDL_PollEvent(&event)){
            switch(event.type){
            case SDL_EVENT_QUIT:
            running = false;
            break;
            case SDL_EVENT_KEY_DOWN:
            if(event.key.key == SDLK_ESCAPE){
            running = false;
            }else if(event.key.key == SDLK_RETURN){
                //gameState.playerPause=!gameState.playerPause;
                if(gameState.inMenu){
                    gameState.inMenu=false;
                }else{
                gameState.gamePause=!gameState.gamePause;
                }
                //SDL_Log("PLAYER PAUSED");
            }
            if(event.key.key == SDLK_I){
                spinLock=true;
            }
            break;
            case SDL_EVENT_MOUSE_WHEEL:
               mouseState.scrlWheel=event.wheel.integer_y;
               wheelEvent=true;
            break;
        }
        }
        if(!wheelEvent){
            mouseState.scrlWheel=0;
        }
        while(spinLock){
            SDL_PumpEvents();
            SDL_PollEvent(&event);
            switch(event.type){
            case SDL_EVENT_KEY_DOWN:
            if(event.key.key == SDLK_P){
                spinLock = false;
            }
            if(event.key.key == SDLK_O){
                goto exit;
            }
            }
        }
        exit:
        if(gameState.inMenu||gameState.menuMode==ONEPLAYER){
        runGame(&mario,renderer,keyboardState,windowTexture,window);
        }else if(gameState.menuMode==LEVELEDITOR){
            static bool startUp=1;
            if(startUp==1){
                initLevelEditor(renderer,window);
                startUp=0;
            }
            runLevelEditor(renderer,window,keyboardState,windowTexture);
        //renderLevelEditor(renderer);
            renderToWindow(renderer,windowTexture,window);
        }else if(gameState.menuMode==LEVELSELECT){
            static bool levelSelected = false;
            if(levelSelected){
                continue;
            }
            levelSelected=true;
            char *newPath = SDL_malloc(PATHLEN);
            SDL_snprintf(newPath,PATHLEN,"%slevels/",SDL_GetBasePath());
            SDL_ShowOpenFileDialog(loadLevelFromDialogCallBack,&levelSelected,NULL,NULL,0,newPath,false);//callback flips levelSelected back and puts us back in menu mode
            SDL_free(newPath);
            continue;
        }else if(gameState.menuMode==TWOPLAYER){
            continue;
        }


//      end of frame
        ticksElapsed=SDL_GetTicksNS()-startTicks;
        //delays if frame is done before rendering
        if(DELAY > ticksElapsed){
        //SDL_Delay(DELAY-ticksElapsed);
        SDL_DelayPrecise(DELAY-ticksElapsed);
        }else{
            //SDL_Log("frame stutter");
        }
    }
    SDL_DestroyWindow(window);
    endRenderer(renderer);
    //SDL_DestroyTexture(marioTexture);
    SDL_Quit();
    return 0;
}

void runGame(Player *mario,SDL_Renderer *renderer,const bool *keyboardState,SDL_Texture *windowTexture,SDL_Window *window){
    UpdatePrng();

    if(gameState.playerPause) return;
        SDL_PumpEvents();
        //frameRuleTick();
        gameState.frameCounter++;
        updateFlashState();
        marioInvincibleTick(mario);
        if(!gameState.gamePause){
        //collisionCheck(&mario);
        manageInput(mario,keyboardState);
        //SDL_Log("%f",gameState.marioGravity);
        collisionCheck(mario);
        readEnemyData();
        enemyAI(mario);//:( seperate from mario for so long
        FireBallAi();
            timerTick();
        if(*gameState.pFrameRuleCounter==0){
            if(gameState.multiCoin.timer){
            gameState.multiCoin.timer--;
            SDL_Log("multi coin timer %d",gameState.multiCoin.timer);
            }
            if(mario->starTimer){
                mario->starTimer--;
                if(!mario->starTimer){
                    mario->pallete = mario->hasFire ? PALLETE_FIRE : PALLETE_MARIO;
                }
            }
            //star power 35 frame rules
        }
        frameRuleTick();
        if(mario->stompTimer){
            mario->stompTimer--;
        }
        }
        updateAnimations(mario);
                //for enemy collision
            mario->marioEnemyHitbox.w = mario->w-4;
            mario->marioEnemyHitbox.h = mario->h-4;
            mario->marioEnemyHitbox.x = mario->x-4;
            mario->marioEnemyHitbox.y = mario->y-4;
            //SDL_RenderClear(renderer);
        renderGame(renderer,*mario,windowTexture);
        renderToWindow(renderer,windowTexture,window);

}
void renderToWindow(SDL_Renderer *renderer,SDL_Texture *windowTexture,SDL_Window *window){
            /*SDL_SetRenderTarget(renderer,NULL); moved to rendering.c renderGame();
            SDL_RenderClear(renderer);
            SDL_SetRenderLogicalPresentation(renderer,width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX);
            SDL_SetRenderVSync(renderer, 1); 
            SDL_RenderTexture(renderer,windowTexture,NULL,NULL);*/

            SDL_RenderPresent(renderer);
            SDL_SetRenderTarget(renderer,windowTexture);
}