#include"../include/enemyAnimation.h"
#include"../include/game.h"
#include"../include/enemy.h"
#include"../include/constants.h"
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
                return;
            }
        }
        return;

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
                    //if(goombaUpdate==8){
                    //gameState.enemyList[i].mirrored = mirrored;
                    if(mirrored==true){
                    gameState.enemyList[i].selectFrect.x=112;
                    }else{
                    gameState.enemyList[i].selectFrect.x=96;
                    }
                    //}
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
void updateSpiny(int i){//512 for buzzybeate
    if(gameState.enemyList[i].direction==Enemy_Right){
        gameState.enemyList[i].mirrored=true;
    }else{
        gameState.enemyList[i].mirrored=false;
    }
        if(goombaUpdate==8){
            if(mirrored==true){
                gameState.enemyList[i].selectFrect.x=480+gameState.enemyList[i].w;
            }else{
                gameState.enemyList[i].selectFrect.x=480;
            }
        }
        if(gameState.enemyList[i].state==SHELL){
            if(mirrored==true){
                gameState.enemyList[i].selectFrect.x=448+gameState.enemyList[i].w;
            }else{
                gameState.enemyList[i].selectFrect.x=448;
            }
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
void instantDeathAnimation(int i){//do not pass go
        if(gameState.enemyList[i].y > height){
            DestroyEnemy(i);
            //memset(&gameState.fragmentList[i],0,sizeof(brickFragments));
            //amountReduce++;
            return;
        }
        gameState.enemyList[i].frames=0;
        if(gameState.enemyList[i].state==DEAD&&gameState.enemyList[i].rotState==ROT_FLIPPED)
        gameState.enemyList[i].x+=gameState.enemyList[i].xSpeed;
        gameState.enemyList[i].y+=gameState.enemyList[i].ySpeed;
        gameState.enemyList[i].ySpeed+=0.1875;
        return;
        //gameState.fragmentList[i].frames++;
        //0.1875
}
void updateEnemy(){
    if(goombaUpdate==8){
        mirrored = (mirrored) ? false : true;
    }

    for(int i=0;i<SPECIAL_SLOT;i++){
        if(gameState.enemyList[i].state==DEAD&&gameState.enemyList[i].rotState==ROT_FLIPPED){
            if(gameState.enemyList[i].id==GREENKOOPA)gameState.enemyList[i].selectFrect.x=160;
            if(gameState.enemyList[i].id==BUZZYBEATLE)gameState.enemyList[i].selectFrect.x=544;
            instantDeathAnimation(i);
            continue;
        }
        if(gameState.enemyList[i].id==GOOMBA){
        updateGoomba(i);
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
        if(gameState.enemyList[i].id==GREENPARATROOPAJUMP){
            updateWalkCycle(i,128);
        }
        if(gameState.enemyList[i].id==SPINY){
            updateSpiny(i);
        }
    }

    if(goombaUpdate==8){
        goombaUpdate=0;
    }
    goombaUpdate++;
}