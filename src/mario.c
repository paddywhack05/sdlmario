#include"../include/game.h"
#include "../include/mario.h"
#include "../include/enemy.h"
#include "../include/animation.h"
void marioLoseLife(Player *mario){
    marioDeathAnimation(mario);
        mario->lives--;
        if(mario->lives<=0){
            SDL_Log("GAME OVER");
        }
}
void marioDamage(Player *mario,int enemyIndex){
    if(mario->hasStar){
        
         //gameState.enemyList[enemyIndex].
    }
    else if(mario->isBig){
        mario->isBig=false;
        mario->invincible=160;//make this work on framerule timer
    }else{
       marioLoseLife(mario);
    }
}
void incrementCoins(Player *mario){
    if(mario->coins<99){
        mario->coins++;
    }else{
        mario->coins=0;
        mario->lives++;
    }
}
void marioPowerUp(Player *mario){
    if(!mario->isBig){
        mario->isBig=true;
        mario->w=16;
        mario->h=32;
        return;
    }
    if(mario->isBig){
        mario->hasFire=true;
        return;
    }
}
void makeMarioHitbox(Player *mario){
    if(!mario->isBig){
        mario->marioEnemyHitbox.w = mario->w-6;
        mario->marioEnemyHitbox.h = mario->h-3;
        mario->marioEnemyHitbox.x = mario->x+3;
        mario->marioEnemyHitbox.y = mario->y+2;
    }else{
        mario->marioEnemyHitbox.x=mario->x+2;
        mario->marioEnemyHitbox.y=mario->y+8;
        mario->marioEnemyHitbox.w=12;
        mario->marioEnemyHitbox.h=24;
    }
}