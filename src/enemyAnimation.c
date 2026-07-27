#include"../include/enemyAnimation.h"
#include"../include/game.h"
#include"../include/enemy.h"

int goombaUpdate=0;
bool mirrored=false;
void updateGoomba(int i){
        if(goombaUpdate==8){
            gameState.enemyList[i].mirrored = mirrored;
        }
        if(gameState.enemyList[i].state==DEAD){
            gameState.enemyList[i].frames++;
            if(gameState.enemyList[i].frames>=42){
                DestroyEnemy(i);
            }
        }

}
void updateKoopa(int i){
    if(gameState.enemyList[i].direction==Enemy_Right){
        gameState.enemyList[i].mirrored=true;
    }else{
        gameState.enemyList[i].mirrored=false;
    }
        if(gameState.enemyList[i].state==DEAD){
            //SDL_Log("koompa frames %d",gameState.enemyList[i].frames);
            gameState.enemyList[i].frames++;
            if(gameState.enemyList[i].frames<=179){
                gameState.enemyList[i].selectFrect.x=160;
                //DestroyEnemy(i);
            }else{
                if(goombaUpdate==8){
                    if(mirrored==true){
                    gameState.enemyList[i].selectFrect.x=160;
                    }else{
                    gameState.enemyList[i].selectFrect.x=176;
                    }
                }
                if(gameState.enemyList[i].frames==240){
                    gameState.enemyList[i].state=ALIVE;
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
        if(gameState.enemyList[i].state==SLIDING||gameState.enemyList[i].state==DEAD){
            gameState.enemyList[i].selectFrect.x=startPos+gameState.enemyList[i].w*2;
        }
    }

void updateEnemy(){
    if(goombaUpdate==8){
        mirrored = (mirrored) ? false : true;
    }

    for(int i=0;i<gameState.currentEnemyIndex;i++){
        if(gameState.enemyList[i].id==GOOMBA){
        updateGoomba(i);
        }
        if(gameState.enemyList[i].id==GREENKOOPA){
        updateKoopa(i);
        }
        if(gameState.enemyList[i].id==BUZZYBEATLE){
        updateWalkCycle(i,512);
        }
    }

    if(goombaUpdate==8){
        goombaUpdate=0;
    }
    goombaUpdate++;
}