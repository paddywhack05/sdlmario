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