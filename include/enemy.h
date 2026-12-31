#ifndef ENEMY_H_
#define ENEMY_H_

#include "../include/game.h"
enum enemyState{
    ALIVE,
    DEAD,
    SLIDING,
    SHELL,
};
enum enemyDirection{
    Enemy_Left=-1,
    Enemy_Right=1,
};
enum enemyTexture{
    NOENEMY,
    MUSHROOM,
    FIREFLOWER,
    STAR,
    ONEUP,
    GOOMBA,
    GREENKOOPA,
    REDKOOPA,
    GREENPARATROOPAJUMP,
    PIRANHAPLANT,
    HAMMERBRO,
    BUZZYBEATLE,
    LAKITU,
    SPINY,
    PODOBOO,
    PLATFORMSTART,

    YPLATFORM,
    YPLATFORMU,
    YPLATFORMD,
    SMALLYPLATFORMU,
    SMALLYPLATFORMD,

    RAILPLATFORM,//1 railplatform is actually 2 rail platforms i wish i was joking
    SMALLRAILPLATFORMU,
    SMALLRAILPLATFORMD,

    SCALEPLATFORM,
    SMALLSCALEPLATFORM,
    DROPPLATFORM,
    SMALLDROPPLATFORM,

    PLATFORMEND,
    ENMEMYMULTIS,

    TWOGOOMBAS,
    THREEGOOMBAS,

    ENEMYEND,
};
enum layer{
    BACKGROUND,
    FOREGROUND,
};
extern int powerUpIndex;
void addEnemy(int xIndex, int yIndex,Enemy enemy);
void marioCollision(Player *mario,int index);
void DestroyEnemy(int index);
void enemyAI(Player *mario);
void SpawnPowerUp(Player *mario,int tileY, int tileX);
void SpawnStar(Player *mario,int tileY, int tileX);
void SpawnOneUp(Player *mario,int tileY, int tileX);
void readEnemyData();
int getEnemyMulti(int id,Enemy *enemy);//returns amount and changes pointer data to the correct enemy
#endif