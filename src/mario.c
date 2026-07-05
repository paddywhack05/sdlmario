#include"../include/game.h"
#include "../include/mario.h"
void marioLoseLife(Player *mario){
        mario->lives--;
        if(mario->lives<=0){
            SDL_Log("GAME OVER");
        }
}
void marioDamage(Player *mario,int enemyIndex){
    if(mario->isBig){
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