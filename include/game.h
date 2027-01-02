
#ifndef GAME_H_
#define GAME_H_
#include<SDL3/SDL.h>
#include "level.h"
extern SDL_FRect baseMarioSprite;
extern SDL_Color bgColor;
extern SDL_Color marioColor;
extern SDL_Color tileColor;
extern SDL_Color greenColor;
#define SPECIAL_SLOT 5
extern int levelTime;
enum rotState{
    ROT_DEFAULT,
    ROT_MIRRORED,
    ROT_FLIPPED
};
enum LevelTypes{
    OVERWORLD,
    UNDERWORLD,
    CASTLE,
    UNDERWATER,
};
enum specialTypes{
    NONE_SPECIAL,
    MUSHROOM_SPECIAL,
    SNOW_SPECIAL,
};
typedef struct
{
    int id;
    float ySpeed;
    float xSpeed;
    float x;
    float y;
    float w;
    float h;

    SDL_FRect selectFrect;
    SDL_FRect hitBox;

    bool mirrored;
    int layer;
    int state;
    int rotState;
    int frames;
    int direction;
//
    int data1;
    int data2;
    int data3;
}Enemy;

typedef struct
{
    int id;
    float ySpeed;
    float xSpeed;
    float x;
    float y;
    float w;
    float h;

    SDL_FRect selectFrect;
    SDL_FRect hitBox;

    bool mirrored;
    int layer;
    int state;
    int rotState;
    int frames;
    int direction;
//
    int timer;
    int combo;
    int data3;
}ShellEnemy;

typedef struct
{
    int id;
    float ySpeed;
    float xSpeed;
    float x;
    float y;
    float w;
    float h;

    SDL_FRect selectFrect;
    SDL_FRect hitBox;

    bool mirrored;
    int layer;
    int state;
    int rotState;
    int frames;
    int direction;
//
    int maxY;
    int timer;
    int data3;
}PiranahPlant;

typedef struct
{
    int id;
    float ySpeed;
    float xSpeed;
    float x;
    float y;
    float w;
    float h;

    SDL_FRect selectFrect;
    SDL_FRect hitBox;

    bool mirrored;
    int layer;
    int state;
    int rotState;
    int frames;
    int direction;
//
    int linkedPlat;
    int maxY;
    int data3;
}ScalePlat;

typedef struct
{
    int state;
    int frames;
    int y;
    int x;
    int yOffset;
    int bouncyPallete;
    SDL_FRect selectFRectBox;
    meta_tile *tile_pointer;
    meta_tile copyTile;
}BouncyBlock;
typedef struct
{
    bool isCoin;
    int state;
    int frames;
    float x;
    float y;
    int w;
    int h;
    SDL_FRect selectFrect;
}tempSprite;

typedef struct
{
    int state;
    int frames;
    float x;
    float y;
    float xSpeed;
    float ySpeed;
    int w;
    int h;
    SDL_FRect selectFrect;
}brickFragments;

typedef struct
{
    int state;
    int frames;
    int rotation;
    int direction;
    float x;
    float y;
    float xSpeed;
    float ySpeed;
    int w;
    int h;
    SDL_FRect selectFrect;
}fireBall;

typedef struct
{
    Uint8 timer;
    meta_tile* blockPointer;

}multiCoinBlock;

typedef struct
{
    SDL_FRect marioEnemyHitbox;
    int lives;
    int animationState;
    int w;
    int h;
    int score;
    int coins;
    int pallete;
    float x;
    float y;
    float xSpeed;
    float ySpeed;
    int subXSpeed;
    int gravityIndex;
    bool mirrored;
    bool isBig;
    bool hasFire;
    int invincible;
    int starTimer;
    int stompTimer;
    bool grounded;
    int groundPlatform;
    bool crouched;
}Player;
typedef struct
{
    float JumpGravity;
    float FallGravity;
}GravityValues;

typedef struct
{
    bool playerPause;
    bool gamePause;
    bool inMenu;
    Uint8 frameCounter;
    Uint8 *pFrameRuleCounter;
    int timer;
    int world;
    int level;
    int currentEnemyIndex;
    int currentSpriteIndex;
    int currentFragmentIndex;
    int currentFireBallIndex;
    int loading;
    int levelPallete;//general pallete of the level
    int worldType;//i think for stages with weird palletes like 6-3 effects enemies effects TILE_COIN and bouncing question block colour 
    int specialPallete;//only effects the TILE_PIPES metatiles
    int shellScoreCombo;
    int scoreCombo;
    int menuMode;
    float marioGravity;
    SDL_Color backgroundColor;
    Uint8 PRNG[7];//56 bit pseudo random bits $07a7 in dis asm
    GravityValues gravityArray[6];
    Enemy enemyList[6];
    tempSprite tempSprites[3];
    brickFragments fragmentList[8];
    fireBall fireBalls[2];
    BouncyBlock bouncingBlock;
    multiCoinBlock multiCoin;

}game_t;
enum marioPallete{
    PALLETE_MARIO,
    PALLETE_LUIGI,
    PALLETE_FIRE,
    PALLETE_INV1,
    PALLETE_INV2OW,
    PALLETE_INV3OW,
};
enum menuSelect{
    ONEPLAYER,
    TWOPLAYER,
    LEVELEDITOR,
    LEVELSELECT,
};
extern game_t gameState;
extern int scoreArray[11];
void frameRuleTick();
void timerTick();
void InitGameState();
void UpdatePrng();
//void incrementCoins(Player *mario);
//void marioDamage(Player *mario);
#endif