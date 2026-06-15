
#ifndef GAME_H_
#define GAME_H_
#define subpixel 0.0625
#include<SDL3/SDL.h>
#include "level.h"
extern SDL_FRect baseMarioSprite;
extern SDL_Color bgColor;
extern SDL_Color marioColor;
extern SDL_Color tileColor;
extern SDL_Color greenColor;
extern int frameRule;
extern int levelTime;
typedef struct
{
    char name[20];
    int health;
    int state;
    int frames;
    int x;
    int y;
    int w;
    int h;
    SDL_FRect hitBox;
}Enemy;

typedef struct
{
    int state;
    int frames;
    int y;
    int x;
    int yOffset;
    SDL_FRect selectFRectBox;
    meta_tile *tile_pointer;
    meta_tile copyTile;
}BouncyBlock;
typedef struct
{
    int state;
    int frames;
    int x;
    int y;
    int w;
    int h;
    SDL_FRect selectFrect;
}tempSprite;

typedef struct
{
    SDL_FRect marioEnemyHitbox;
    int lives;
    int animationState;
    int w;
    int h;
    int score;
    int coins;
    float x;
    float y;
    float xSpeed;
    float ySpeed;
    bool mirrored;
    bool isBig;
    bool hasFire;
    bool grounded;
}Player;
typedef struct
{
    int timer;
    Enemy enemyList[5];
    BouncyBlock bouncingBlock;

}game_t;
extern game_t gameState;
void frameRuleTick();
void timerTick();
void InitGameState();
void incrementCoins(Player *mario);
#endif