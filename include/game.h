
#ifndef GAME_H_
#define GAME_H_
#define subpixel 0.0625
#include<SDL3/SDL.h>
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
    int x;
    int y;
}Enemy;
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

}game_t;

void frameRuleTick();
void timerTick();
#endif