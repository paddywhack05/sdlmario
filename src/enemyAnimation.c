#include"../include/enemyAnimation.h"
#include"../include/game.h"
#include"../include/enemy.h"
#include"../include/constants.h"
int goombaUpdate=0;
bool mirrored=false;
int updateGoomba(int i){
        if(goombaUpdate==8){
            gameState.enemyList[i].mirrored = mirrored;
        }
        if(gameState.enemyList[i].state==DEAD){
            gameState.enemyList[i].frames++;
            if(gameState.enemyList[i].frames>=42){
                DestroyEnemy(i);
                return -1;
            }
        }
        return 0;

}
void updateKoopa(int i){
    if(gameState.enemyList[i].direction==Enemy_Right){
        gameState.enemyList[i].mirrored=true;
    }else{
        gameState.enemyList[i].mirrored=false;
    }
        if(gameState.enemyList[i].state==SHELL){
            ShellEnemy* koopa = (ShellEnemy *)(&gameState.enemyList[i]);
            if(!(*gameState.pFrameRuleCounter)){//get up works on frame rules
                if(koopa->timer){
                    SDL_Log("timer tick koopa %d,frameruletimer %d",koopa->timer,*gameState.pFrameRuleCounter);
                    koopa->timer--;
                }
            }
            //SDL_Log("koompa frames %d",gameState.enemyList[i].frames);
            gameState.enemyList[i].frames++;
            if(gameState.enemyList[i].frames<=179){
                gameState.enemyList[i].selectFrect.x=160;
                //DestroyEnemy(i);
            }else{
                //if(goombaUpdate==8){
                    if(mirrored==true){
                    gameState.enemyList[i].selectFrect.x=160;
                    }else{
                    gameState.enemyList[i].selectFrect.x=176;
                    }
                //}
                if(/*gameState.enemyList[i].frames==240*/!koopa->timer){
                    gameState.enemyList[i].state=ALIVE;
                    gameState.enemyList[i].xSpeed=(0.5)*gameState.enemyList[i].direction;
                    gameState.enemyList[i].frames=0;
                    if(goombaUpdate==8){
                    //gameState.enemyList[i].mirrored = mirrored;
                    if(mirrored==true){
                    gameState.enemyList[i].selectFrect.x=112;
                    }else{
                    gameState.enemyList[i].selectFrect.x=96;
                    }
                    }
                }
            }
        }else if(goombaUpdate==8){
            //gameState.enemyList[i].mirrored = mirrored;
            if(mirrored==true){
                gameState.enemyList[i].selectFrect.x=112;
            }else{
                gameState.enemyList[i].selectFrect.x=96;
            }
        }
        if(gameState.enemyList[i].state==SLIDING){
            gameState.enemyList[i].selectFrect.x=160;
        }
}
void updateBuzzyBeatle(int i){
            
    ShellEnemy* buzzy = (ShellEnemy *)(&gameState.enemyList[i]);
    if(gameState.enemyList[i].state==SHELL){
            if(!(*gameState.pFrameRuleCounter)){//get up works on frame rules
                if(buzzy->timer){
                    SDL_Log("timer tick buzzy %d,frameruletimer %d",buzzy->timer,*gameState.pFrameRuleCounter);
                    buzzy->timer--;
                }
            }
        }
    if(gameState.enemyList[i].direction==Enemy_Right){
        gameState.enemyList[i].mirrored=true;
    }else{
        gameState.enemyList[i].mirrored=false;
    }
    if(!buzzy->timer){
        gameState.enemyList[i].state=ALIVE;
        gameState.enemyList[i].xSpeed=(0.5)*gameState.enemyList[i].direction;
        gameState.enemyList[i].frames=0;
    }
        if(goombaUpdate==8){
            if(mirrored==true){
                gameState.enemyList[i].selectFrect.x=512+gameState.enemyList[i].w;
            }else{
                gameState.enemyList[i].selectFrect.x=512;
            }
        }
        if(gameState.enemyList[i].state==SLIDING||gameState.enemyList[i].state==DEAD||gameState.enemyList[i].state==SHELL){
            gameState.enemyList[i].selectFrect.x=544;//5+gameState.enemyList[i].w*2;
        }
    }

void updateWalkCycle(int i,int startPos){//512 for buzzybeate
    if(gameState.enemyList[i].direction==Enemy_Right){
        gameState.enemyList[i].mirrored=true;
    }else{
        gameState.enemyList[i].mirrored=false;
    }
        if(goombaUpdate==8){
            if(mirrored==true){
                gameState.enemyList[i].selectFrect.x=startPos+gameState.enemyList[i].w;
            }else{
                gameState.enemyList[i].selectFrect.x=startPos;
            }
        }
        if(gameState.enemyList[i].state==SLIDING||gameState.enemyList[i].state==DEAD||gameState.enemyList[i].state==SHELL){
            gameState.enemyList[i].selectFrect.x=startPos+gameState.enemyList[i].w*2;
        }
    }
    //int instaDeathIndexArray[6];
    //int instaDeathIndexSize=0;
int instantDeathAnimation(int i){//do not pass go
        if(gameState.enemyList[i].y > height){
            DestroyEnemy(i);
            //memset(&gameState.fragmentList[i],0,sizeof(brickFragments));
            //amountReduce++;
            return -1;
        }
        gameState.enemyList[i].frames=0;
        if(gameState.enemyList[i].state==DEAD&&gameState.enemyList[i].rotState==ROT_FLIPPED)
        gameState.enemyList[i].x+=gameState.enemyList[i].xSpeed;
        gameState.enemyList[i].y+=gameState.enemyList[i].ySpeed;
        gameState.enemyList[i].ySpeed+=0.1875;
        return 0;
        //gameState.fragmentList[i].frames++;
        //0.1875
}
void updateEnemy(){
    if(goombaUpdate==8){
        mirrored = (mirrored) ? false : true;
    }
     //condition should exit after the last element needed (current enemy index is 1 ahead of the actual final index)
     //i=4 cei = 5 condition
     //i=3 cei = 4 after body
     //i=4 cei = 4 increment (false)

    //say an enemy is destroyed the i += makes this happen instead of skipping a value
     // i=2; cei=4 condition (true)
     //i=1; cei=3; after body
     //i=2; cei=3; after inc
     //the destroy function moves values back instead of loop moving forward in case of destruction
     
    for(int i=0;i<gameState.currentEnemyIndex;i++){
        if(gameState.enemyList[i].state==DEAD&&gameState.enemyList[i].rotState==ROT_FLIPPED){
            if(gameState.enemyList[i].id==GREENKOOPA)gameState.enemyList[i].selectFrect.x=160;
            if(gameState.enemyList[i].id==BUZZYBEATLE)gameState.enemyList[i].selectFrect.x=544;
            i += instantDeathAnimation(i);//this is super dumb but i just realised i fucked up making the function fill gaps it might cause a skip if i dont
            continue;
        }
        if(gameState.enemyList[i].id==GOOMBA){
        i+=updateGoomba(i);
        }
        if(gameState.enemyList[i].id==GREENKOOPA||gameState.enemyList[i].id==REDKOOPA){
        updateKoopa(i);
        }
        if(gameState.enemyList[i].id==BUZZYBEATLE){
        //updateWalkCycle(i,512);
        updateBuzzyBeatle(i);
        }
        if(gameState.enemyList[i].id==PIRANHAPLANT){
        updateWalkCycle(i,192);//maybe no the best function name
        }
    }

    if(goombaUpdate==8){
        goombaUpdate=0;
    }
    goombaUpdate++;
}