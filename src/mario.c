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
    //(void)enemyIndex;//for -W options
    int score=0;
    if(mario->starTimer){
        if(gameState.enemyList[enemyIndex].id>GOOMBA){
            score=1;
        }
        addInstaDeathAnimation(enemyIndex,mario->xSpeed < 0 ? Enemy_Left : Enemy_Right,score);
         //gameState.enemyList[enemyIndex].
         return;
    }
    if(mario->invincible){
        return;
    }
    if(mario->hasFire){
        mario->hasFire=false;
        mario->pallete=PALLETE_MARIO;
    }
    if(mario->isBig){
        mario->isBig=false;
        mario->crouched=false;
        mario->w=16;
        mario->h=16;
        mario->y+=mario->h;
        mario->invincible=1;//make this work on framerule timer
        AddFreezeAnimation();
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
    //48 frame pause
    if(!mario->isBig){
        mario->isBig=true;
        mario->w=16;
        mario->h=32;
        mario->y-=16;
        return;
    }
    if(mario->isBig){
        mario->hasFire=true;
        mario->pallete=PALLETE_FIRE;
        return;
    }
}
void marioSetStarPower(Player *mario){
    mario->starTimer=35;
}
void marioInvincibleTick(Player *mario){
    if(!mario->invincible){
        return;
    }
    if(mario->invincible>=160){
        mario->invincible=0;
        return;
    }
    if(gameState.gamePause){
        if(mario->invincible==2){
            mario->invincible=1;
        }
        else{
           mario->invincible++; 
        }
        return;
    }
        mario->invincible++;
    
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
    if(mario->crouched){
        mario->marioEnemyHitbox.y=mario->y+20;
        mario->marioEnemyHitbox.h=12;
    }
        
    
}
int getMarioPoints(Player *mario,SDL_FPoint *pointArray){
    SDL_FPoint headPoint;
    SDL_FPoint leftShoulderPoint;
    SDL_FPoint rightShoulderPoint;
    SDL_FPoint leftLegPoint;
    SDL_FPoint rightLegPoint;

    //for big mario
    SDL_FPoint leftChestPoint;
    SDL_FPoint rightChestPoint;
    if(!mario->isBig||mario->crouched){
        if(mario->crouched){
            mario->h=mario->h/2;
            mario->y=mario->y+mario->h;
        }
    headPoint.x=(mario->x+(mario->w/2));
    headPoint.y=(mario->y +1);

    leftShoulderPoint.x=(mario->x+2);
    leftShoulderPoint.y=(mario->y+(mario->h/2)-1);

    rightShoulderPoint.x=(mario->x+mario->w-3);
    rightShoulderPoint.y=(mario->y+(mario->h/2)-1);

    leftLegPoint.x=(mario->x+3);
    leftLegPoint.y=(mario->y+mario->h-1);

    rightLegPoint.x=(mario->x+mario->w-4);
    rightLegPoint.y=(mario->y+mario->h-1);

    pointArray[0]=headPoint;
    pointArray[1]=leftShoulderPoint;
    pointArray[2]=rightShoulderPoint;
    pointArray[3]=leftLegPoint;
    pointArray[4]=rightLegPoint;
    
        if(mario->crouched){
            mario->y=mario->y-mario->h;
            mario->h=mario->h*2;
        }
    return 5;
    }
    else{
        headPoint.x=(mario->x+(mario->w/2));
        headPoint.y=(mario->y +3);

        leftShoulderPoint.x=(mario->x+2);
        leftShoulderPoint.y=(mario->y+7);

        rightShoulderPoint.x=(mario->x+mario->w-3);
        rightShoulderPoint.y=(mario->y+7);
        //big mario specific
        leftChestPoint.x=(mario->x+2);
        leftChestPoint.y=(mario->y+(mario->h/2)+7);

        rightChestPoint.x=(mario->x+mario->w-3);
        rightChestPoint.y=(mario->y+(mario->h/2)+7);

        leftLegPoint.x=(mario->x+3);
        leftLegPoint.y=(mario->y+mario->h-1);

        rightLegPoint.x=(mario->x+mario->w-4);
        rightLegPoint.y=(mario->y+mario->h-1);

        pointArray[0]=headPoint;

        pointArray[1]=leftShoulderPoint;
        pointArray[2]=rightShoulderPoint;
        //big mario
        pointArray[3]=leftChestPoint;
        pointArray[4]=rightChestPoint;

        pointArray[5]=leftLegPoint;
        pointArray[6]=rightLegPoint;
        return 7;
    }
}
int *PlayerScore;
const float *pMarioX_RO;
void initPlayerScorePointer(Player *mario){
    PlayerScore = &mario->score;
    pMarioX_RO = &mario->x;
}