#include "../include/enemy.h"
#include "../include/game.h"
#include "../include/camera.h"
#include "../include/animation.h"
#include "../include/mario.h"
#include "../include/enemyData.h"
#include "../include/level.h"
#include"../include/constants.h"
#include"../include/tiles.h"
void initScalePlatform(ScalePlat *platform){
int xIndex=(int)(platform->x)+16;
xIndex/=16;
    int yIndex=0;
    for(int i=14/*(int)(platform->y)%16*/; i>0; i--){
        SDL_Log("looping xindex %d",xIndex);
        if(tileMap[i][xIndex].tile_type==PULLEYLEFT||tileMap[i][xIndex].tile_type==PULLEYRIGHT){
            SDL_Log("found it %d",i);
            yIndex=i;
            break;
        }
    }
    platform->maxY=(yIndex*16)+16;
}
void addEnemy(int yIndex, int xIndex,Enemy enemy){
    SDL_Log("adddddd ennemmyy y:%d,x:%d",yIndex,xIndex);

    for(int i=0;i<SPECIAL_SLOT;i++){
        if(gameState.enemyList[i].id==0){
        memcpy(&gameState.enemyList[i],&enemy,sizeof(Enemy));
        if(enemy.id==SCALEPLATFORM){
            ScalePlat *platform = (ScalePlat*)&gameState.enemyList[i];
            initScalePlatform(platform);
        }
        return;
        }
    }
    SDL_Log("enemylist full");
}
void frenzyEnemies(Enemy enemy, int numSpawn){
    for(int i=0;i<numSpawn;i++){
        addEnemy(0,0,enemy);
        enemy.x+=24;
        enemy.hitBox.x+=24;
    }
}
void readEnemyData(){
    for(int i = 0;i<15;i++){
        for(int j = 0;j<18;j++){
            if(enemyMap[i][j+mapOffSet]){
                if(enemyMap[i][j+mapOffSet]>ENMEMYMULTIS){

                Enemy enemy;
                    switch (enemyMap[i][j+mapOffSet])
                    {
                    case TWOGOOMBAS:
                    enemy = pEnemyStructArray[GOOMBA];
                    enemy.x=(j+mapOffSet)*16;
                    enemy.y=i*16;
                    enemy.y+=16-enemy.h;//dont spawn in the ground
                    enemy.hitBox.x+=enemy.x;
                    enemy.hitBox.y+=enemy.y;
                    frenzyEnemies(enemy,2);
                    memset((void *)&enemyMap[i][j+mapOffSet],0,sizeof(Uint8));
                        break;
                    case THREEGOOMBAS:
                    enemy = pEnemyStructArray[GOOMBA];
                    enemy.x=(j+mapOffSet)*16;
                    enemy.y=i*16;
                    enemy.y+=16-enemy.h;//dont spawn in the ground
                    enemy.hitBox.x+=enemy.x;
                    enemy.hitBox.y+=enemy.y;
                    frenzyEnemies(enemy,3);
                    memset((void *)&enemyMap[i][j+mapOffSet],0,sizeof(Uint8));
                    break;
                    default:
                        break;
                    }
                }else{
                Enemy enemy = pEnemyStructArray[enemyMap[i][j+mapOffSet]];
                enemy.x+=(j+mapOffSet)*16;
                enemy.y+=i*16;
                enemy.hitBox.x+=enemy.x;
                enemy.hitBox.y+=enemy.y;
                if(enemy.id==PIRANHAPLANT){
                    enemy.data1=enemy.y-24;//data 1 is maxy and not bothered casting
                }
                addEnemy(i,j+mapOffSet,enemy);
                memset((void *)&enemyMap[i][j+mapOffSet],0,sizeof(Uint8));
                }
            }
        }
    }
}
void stompEnemy(Player *mario,int index){
    int score=gameState.scoreCombo;
    if(mario->starTimer){
        addInstaDeathAnimation(index,mario->xSpeed < 0 ? Enemy_Left : Enemy_Right,score);
        //mario->score+=scoreArray[score];
        return;
    }
    if(gameState.enemyList[index].id==GOOMBA){
        mario->ySpeed = -4;
        gameState.enemyList[index].frames=0;
        gameState.enemyList[index].state=DEAD;//this should trigger a timer that deletes the enemy but sometimes its weird
        gameState.enemyList[index].selectFrect.x=32;
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
        mario->score+=scoreArray[score];
    }
    if(gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA){
        ShellEnemy* koopa = (ShellEnemy*)&gameState.enemyList[index];
        mario->ySpeed = -4;
        gameState.enemyList[index].frames=0;
        gameState.enemyList[index].state=SHELL;
        //gameState.enemyList[index].timer=16;
        koopa->timer=16;
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
        mario->score+=scoreArray[score];
    }
    if(gameState.enemyList[index].id==GREENPARATROOPAJUMP){

        mario->ySpeed = -4;
        gameState.enemyList[index].id=GREENKOOPA;
        gameState.enemyList[index].direction= (gameState.enemyList[index].direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
        gameState.enemyList[index].xSpeed=-gameState.enemyList[index].xSpeed;
            score=gameState.scoreCombo+2;//might always give 400 to hard to find out does not increment score couner im sure
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
        mario->score+=scoreArray[score];
        gameState.enemyList[index].frames=0;
        return;//no inc
    }
    if(gameState.enemyList[index].id==BUZZYBEATLE){
        ShellEnemy* buzzy = (ShellEnemy*)&gameState.enemyList[index];
        mario->ySpeed = -4;
        gameState.enemyList[index].frames=0;
        gameState.enemyList[index].state=SHELL;
        buzzy->timer=16;
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
        mario->score+=scoreArray[score];
    }
    if(gameState.scoreCombo<10){
    gameState.scoreCombo++;
    }
}
void marioCollision(Player *mario,int index){

    //42
    if(gameState.enemyList[index].state==DEAD&&gameState.enemyList[index].rotState==ROT_FLIPPED){
        return;
    }
    if(gameState.enemyList[index].id==PIRANHAPLANT){
        marioDamage(mario,index);
    }
    if(gameState.enemyList[index].id==SPINY){
        marioDamage(mario,index);
    }
    if(gameState.enemyList[index].id==GOOMBA||gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA||gameState.enemyList[index].id==BUZZYBEATLE||gameState.enemyList[index].id==GREENPARATROOPAJUMP){
        SDL_Log("enemy intersect");
        if((mario->grounded||mario->ySpeed<0)&&(gameState.enemyList[index].state==ALIVE)){

            SDL_Log("mario damage");
            //if(!(gameState.enemyList[index].state==SLIDING&&gameState.enemyList[index].frames)){
            //if(gameState.enemyList[index].id!=GREENKOOPA||gameState.enemyList[index].frames==0){
                marioDamage(mario,index);
            //}
           // return;
            //}

        }
        /*if((gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA||gameState.enemyList[index].id==BUZZYBEATLE)&&(gameState.enemyList[index].frames)&&gameState.enemyList[index].state==SLIDING){
        gameState.enemyList[index].frames--;this is not called every frame its dumb i need a diff way to make mario not get hurt after stomping paratroopa or shell like a variable
        }*/
        if((mario->grounded||mario->ySpeed<0)&&(gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA||gameState.enemyList[index].id==BUZZYBEATLE)&&gameState.enemyList[index].state==SLIDING&&!(gameState.enemyList[index].frames)){
            marioDamage(mario,index);
            return;
        }
        if(!mario->grounded&&mario->ySpeed>0){
            if((gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA||gameState.enemyList[index].id==BUZZYBEATLE)&&gameState.enemyList[index].state==SHELL){
                gameState.enemyList[index].state=SLIDING;
                mario->ySpeed=0;
                gameState.enemyList[index].frames=16;
                if(mario->marioEnemyHitbox.x+cameraPos<gameState.enemyList[index].hitBox.x){
                    gameState.enemyList[index].direction=Enemy_Right;
                    gameState.enemyList[index].xSpeed=3.0;
                }else{
                    gameState.enemyList[index].direction=Enemy_Left;
                    gameState.enemyList[index].xSpeed= -3.0;
                }
                gameState.scoreCombo+=2;
                if(gameState.scoreCombo>10){
                    gameState.scoreCombo=10;
                }
                int score = gameState.scoreCombo;
                addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
                mario->score+=scoreArray[score];
            }else if(gameState.enemyList[index].state==ALIVE){
            stompEnemy(mario,index);
            }else if(gameState.enemyList[index].state==SLIDING){
                SDL_Log("koopa frames %d",gameState.enemyList[index].frames);
            if(!(gameState.enemyList[index].frames)){
                stompEnemy(mario,index);
                //gameState.enemyList[index].frames=16;
            }else{
                //gameState.enemyList[index].frames--;
            }
            //mario->ySpeed = -4;
            }
            return;
        }
        if(mario->grounded&&(gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==REDKOOPA||gameState.enemyList[index].id==BUZZYBEATLE)&&gameState.enemyList[index].state==SHELL){
            if(mario->marioEnemyHitbox.x+cameraPos<gameState.enemyList[index].hitBox.x){
                    gameState.enemyList[index].direction=Enemy_Right;
                    gameState.enemyList[index].xSpeed = 3.0;
                }else{
                    gameState.enemyList[index].direction=Enemy_Left;
                    gameState.enemyList[index].xSpeed = -3.0;
                }
            gameState.enemyList[index].state = SLIDING;
            gameState.enemyList[index].frames=16;

            gameState.scoreCombo+=2;
            int score = gameState.scoreCombo;
            addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),score);
            mario->score+=scoreArray[score];
        }
        else if(mario->grounded&&(gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==GREENKOOPA||gameState.enemyList[index].id==BUZZYBEATLE)&&gameState.enemyList[index].state==SLIDING){
            //gameState.enemyList[index].frames=0;
            //gameState.enemyList[index].state=DEAD;
            if(!gameState.enemyList[index].frames){
            marioDamage(mario,index);
            }
            //stompEnemy(mario,index);
        }
    }
    if(gameState.enemyList[index].id==ONEUP){
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),10);
        mario->lives++;
        DestroyEnemy(index);
    }
    if(gameState.enemyList[index].id==MUSHROOM||gameState.enemyList[index].id==FIREFLOWER){
        if(!mario->hasFire){
            AddFreezeAnimation();//48 frame delay
            if(mario->isBig){
                addFirePowerUpAnimation();
            }
        }
        marioPowerUp(mario);
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),5);//5 is 1000
        mario->score+=scoreArray[5];
        DestroyEnemy(index);
    }
    if(gameState.enemyList[index].id==STAR){
        marioSetStarPower(mario);
        addScoreBox((int)(gameState.enemyList[index].y),(int)(gameState.enemyList[index].x),5);//5 is 1000
        mario->score+=scoreArray[5];
        DestroyEnemy(index);
    }
}

meta_tile* powerUpPointer;
int powerUpIndex=-1;

void DestroyEnemy(int index){
    memset((void *)&gameState.enemyList[index],0,sizeof(Enemy));
}
void enemyTileCollision(Enemy *enemy){
    //int enemyTileX = (int)SDL_floor((enemy->x/ 16.0));
    //int enemyTileY = (int)SDL_floor((enemy->hitBox.y) / 16.0);
    if(enemy->w==0)return;
    int xOffset= (enemy->direction==Enemy_Left) ? 2 : 14;//2 off set if left 14 if right
    int yOffset=(enemy->h==16) ? 8 :16;
    int enemyTileX = ((int)(enemy->x)+xOffset)>>4;//divide 16
    int enemyTileY = ((int)(enemy->y)+yOffset)>>4;//divide 16
        //for(int i =-2;i<2;i++/*int i =2*enemy->direction; i!=0; i+= (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left*/){
    if(enemyTileY>14||enemyTileY<0)return;
        //if(!tileMap[enemyTileY][enemyTileX+i].isFloor) continue;
        //int etx = (enemyTileX+i)*16;
        //int ety = (enemyTileY)*16;

        //if(enemy->x < etx + 16 && enemy->x + enemy->w > etx){
            //if(enemy->y < ety + 16 && enemy->y + enemy->h > ety){
            if(tileMap[enemyTileY][enemyTileX].isFloor){
                enemy->xSpeed=-(enemy->xSpeed);
                enemy->direction = (enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
                //enemy->x+=enemy->direction;
                //enemy->hitBox.x=enemy->x+2;
                enemy->frames=0;
                return;
            }
           //} 
        //}
    //}
}
void enemyCollision(Enemy *enemy){
    for(int i=0;i<SPECIAL_SLOT;i++){
        if(enemy==&gameState.enemyList[i]) continue;
        if(gameState.enemyList[i].state==DEAD&&gameState.enemyList[i].rotState==ROT_FLIPPED){
        continue;
        }
        //if(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER){
        //    continue;
        //} Check not need as power ups now out of range
        if(enemy->hitBox.x < gameState.enemyList[i].hitBox.x + gameState.enemyList[i].hitBox.w && enemy->hitBox.x + enemy->hitBox.w > gameState.enemyList[i].hitBox.x){
            if(enemy->hitBox.y < gameState.enemyList[i].hitBox.y + gameState.enemyList[i].hitBox.h && enemy->hitBox.y + enemy->hitBox.h > gameState.enemyList[i].hitBox.y){
                if(enemy->state==SLIDING){
                    //ptr are 64 on 64bit system ints are 32 but the subtraction should not be more then 32bit i ghould have just used indexes
                    //int index = enemy - &gameState.enemyList[0];
                    ShellEnemy* shellEnemy = (ShellEnemy*)enemy;
                    if(shellEnemy->combo<10){
                    shellEnemy->combo++;
                    }
                    //gameState.shellScoreCombo++;
                int score=shellEnemy->combo;
                    addInstaDeathAnimation(i,Enemy_Right,score);
                    return;
                }
                if(gameState.enemyList[i].state==SLIDING){
                    return;
                }
                if(enemy->hitBox.x<gameState.enemyList[i].hitBox.x){
                    gameState.enemyList[i].direction=Enemy_Right;
                    gameState.enemyList[i].xSpeed=0.5;
                }else{
                    gameState.enemyList[i].direction=Enemy_Left;
                    gameState.enemyList[i].xSpeed = -0.5;
                }
                return; 
            }
        }
    }
}

void edgeDetection(int index){
    Enemy *enemy = &gameState.enemyList[index];
    SDL_Log("enemy height %f",enemy->h);
    int enemyTileX = (int)SDL_floor((((enemy->x+(enemy->w/2))/*+enemy->direction*/)/ 16.0));
    int enemyTileY = ((int)SDL_floor((enemy->y+enemy->h) / 16.0));
    if(enemyTileY<0||enemyTileY>14) {SDL_Log("too low/high x:%d,y:%d",enemyTileX,enemyTileY);return;}
    if(tileMap[enemyTileY][enemyTileX].isFloor){
        SDL_Log("floor x:%d,y:%d",enemyTileX,enemyTileY);
    }else{
        SDL_Log("no floor x:%d,y:%d",enemyTileX,enemyTileY);
        enemy->xSpeed=-enemy->xSpeed;
        enemy->direction=(enemy->direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
    }
}
void slideShellAi(int i, bool doCollision){
    //gameState.enemyList[i].x+=(gameState.enemyList[i].direction)*3;
    gameState.enemyList[i].x+=gameState.enemyList[i].xSpeed;
    gameState.enemyList[i].hitBox.x=gameState.enemyList[i].x+2;
    enemyTileCollision(&gameState.enemyList[i]);
    if(doCollision){
    enemyCollision(&gameState.enemyList[i]);
    }
    //gameState.enemyList[i].frames=0;
}
void piranahPlantAi(int i){
    PiranahPlant *piranah=(PiranahPlant*)&gameState.enemyList[i];
    //this works
        float midpointPx=piranah->x+(piranah->w/2);//88
        //SDL_Log("%f",(*pMarioX_RO+RcameraPos)-midpointPx);//realMarioX;
        float stopDist = (*pMarioX_RO+RcameraPos)-midpointPx;
        if(piranah->timer){
            piranah->timer--;
            if(piranah->timer==0){
                piranah->direction=(piranah->direction==Enemy_Left) ? Enemy_Right : Enemy_Left;
                piranah->ySpeed= 0.5*piranah->direction;
            }
            //return;
        }
        //if(piranah->y>=piranah->maxY){
        if(piranah->direction==Enemy_Left){
            if(piranah->y!=(float)(piranah->maxY+24)){
                goto skipDistCheck;
            }
        }
        if(piranah->direction==Enemy_Right){
            goto skipDistCheck;
        }
        if(stopDist>0){//diff numbers prolly becuse mario x is measure form left corner i just went off visual;
            if(stopDist<25){
                return;
            }
        }else{
            if(stopDist>-40){
                return;
            }
        }
        skipDistCheck:
        piranah->y+=piranah->ySpeed;
        piranah->hitBox.y+=piranah->ySpeed;
        if(piranah->y==piranah->maxY&&piranah->direction==Enemy_Left){
            piranah->ySpeed=0;  
        if(!piranah->timer){
            piranah->timer=64;
        }
        }
        if(piranah->direction==Enemy_Right){
            
            if(piranah->y==(float)(piranah->maxY+24)){

                piranah->ySpeed=0;
                //piranah->direction=Enemy_Left;
        if(!piranah->timer){
            piranah->timer=64;
        }
            }
        }
        //}
        return;
        //continue;
}
void YPlatformAI(Player *mario,int i){
    Enemy *platform = &gameState.enemyList[i];
    if(platform->direction==Enemy_Left&&platform->y<0){
        platform->y=256;
        platform->hitBox.y=256;
    }else if(platform->direction==Enemy_Right&&platform->y>256){
        platform->y=0;
        platform->hitBox.y=0;
    }
        platform->y+=platform->ySpeed;
        platform->hitBox.y+=platform->ySpeed;
        if(mario->groundPlatform==i){
            mario->y+=platform->ySpeed;
        }
}
void RailPlatformAI(Player *mario,int i){
    Enemy *platform = &gameState.enemyList[i];
    if(platform->direction==Enemy_Left&&platform->y<0){
        platform->y=256;
        platform->hitBox.y=256;
    }else if(platform->direction==Enemy_Right&&platform->y>256){
        platform->y=0;
        platform->hitBox.y=0;
    }
        platform->y+=platform->ySpeed;
        platform->hitBox.y=platform->y;
        if(mario->groundPlatform==i){
            mario->y+=platform->ySpeed;
        }
}
void ScalePlatformAi(Player *mario,int i){

    ScalePlat *platform = (ScalePlat*)&gameState.enemyList[i];
    if(platform->state==DEAD){
        SDL_Log("DEAD plat");
        platform->ySpeed+=0.1875;
        platform->y+=platform->ySpeed;
        platform->hitBox.y=platform->y;
        if(mario->groundPlatform==i){
            mario->y+=platform->ySpeed;
        }
        if(platform->ySpeed>4){
            platform->ySpeed=4;
        }
        return;
    }
    if(platform->linkedPlat==-1){
        for(int j=0;j<SPECIAL_SLOT;j++){//find brother platform
            if(gameState.enemyList[j].id==SCALEPLATFORM&&j!=i){
                gameState.enemyList[j].data1=i;//data 1 is linked plat
                platform->linkedPlat=j;
                break;
            }
        }
    }
    if(platform->linkedPlat==-1){
        return;
    }
    ScalePlat *brotherPlatform = (ScalePlat *)&gameState.enemyList[platform->linkedPlat];
    if(mario->groundPlatform!=i&&mario->groundPlatform!=platform->linkedPlat){
        if((platform->ySpeed!=0)){
            if(platform->ySpeed>0){
                platform->ySpeed-=subsubpixel*5;
            }else{
                platform->ySpeed+=subsubpixel*5;
            }
        }
        //platform->ySpeed=0;
    }

        if(mario->groundPlatform==i){
            platform->ySpeed+=(5*subsubpixel);//05 is added to move force subpixel byte 5/256
            brotherPlatform->ySpeed=-platform->ySpeed;
            platform->direction=Enemy_Right;
            brotherPlatform->direction=Enemy_Left;
            mario->y+=platform->ySpeed;

            if(brotherPlatform->y<brotherPlatform->maxY){
                brotherPlatform->state=DEAD;
                platform->state=DEAD;
                platform->ySpeed=0;
                brotherPlatform->ySpeed=0;

                int finalIndex = platform->maxY/16;
                int startIndex = ((int)platform->y)/16;
                int xIndex=((int)(platform->x)+16)/16;
                for(int i = startIndex-1;i > finalIndex-1;i--){
                    tileMap[i][xIndex]=pLevelTiles[PULLEYROPE];//this is bad but i dont want to make it an 8x8 tile map
                }
                addScoreBox((int)(platform->y),(int)(platform->x),5);
                mario->score+=scoreArray[5];
            }
        }
        
            platform->y+=platform->ySpeed;
            platform->hitBox.y=platform->y;

            if(platform->y<platform->maxY&&platform->linkedPlat!=mario->groundPlatform){
                platform->ySpeed=0;
                platform->y+=2;
                brotherPlatform->ySpeed=0;
                brotherPlatform->y-=2;
            }
}
void DropPlatformAi(Player *mario,int i){
    Enemy *platform = &gameState.enemyList[i];
    if(mario->groundPlatform==i){
        mario->y+=platform->ySpeed;
        platform->y+=platform->ySpeed;
        platform->hitBox.y=platform->y;

        platform->ySpeed+=0.5;
        if(platform->ySpeed>2.25){
            platform->ySpeed=2.25;
        }
    }else{
        platform->ySpeed=0;
    }
}
void paratroopaJumpAI(int i){
    
}
void lakituAi(Player *mario,int i){
    Enemy *lakitu = &gameState.enemyList[i];
    if((mario->x+RcameraPos)>lakitu->x){
        lakitu->mirrored=true;
    }else{
        lakitu->mirrored=false;
    }
}
void moveEnemy(Player *mario){
    for(int i=0;i<SPECIAL_SLOT+1;i++){
        //SDL_Log("enemy id %d",gameState.enemyList[i].id);
        if(gameState.enemyList[i].id==0){
            continue;
        }
        if(gameState.enemyList[i].id==RAILPLATFORM){
            RailPlatformAI(mario,i);
            continue;
        }
        if(gameState.enemyList[i].id==YPLATFORM){
            YPlatformAI(mario,i);
            continue;
        }
        if(gameState.enemyList[i].id==SCALEPLATFORM){
            ScalePlatformAi(mario,i);
            continue;
        }
        if(gameState.enemyList[i].id==DROPPLATFORM){
            DropPlatformAi(mario,i);
            continue;
        }
        //enemyCollision(&gameState.enemyList[i]);
        bool doCollision=true;
        //enemyTileCollision(&gameState.enemyList[i]);
        if(1 != (gameState.frameCounter%2)){
            doCollision=false;
            //continue;
        }
        if(gameState.bouncingBlock.tile_pointer!=NULL&&gameState.enemyList[i].state!=DEAD && doCollision){
            if(gameState.bouncingBlock.x < gameState.enemyList[i].hitBox.x + gameState.enemyList[i].hitBox.w && gameState.bouncingBlock.x + 16 > gameState.enemyList[i].hitBox.x){
            if(gameState.bouncingBlock.y + gameState.bouncingBlock.yOffset < gameState.enemyList[i].hitBox.y + gameState.enemyList[i].hitBox.h && gameState.bouncingBlock.y + 16 > gameState.enemyList[i].hitBox.y){
                int direction=0;
                float xSpeed=0;
                if(gameState.bouncingBlock.x<gameState.enemyList[i].hitBox.x){
                    direction=Enemy_Right;
                    xSpeed=1;
                }else{
                    direction=Enemy_Left;
                    xSpeed=-1;
                }
                if(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER||gameState.enemyList[i].id==ONEUP){
                    if(gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==ONEUP){
                        gameState.enemyList[i].ySpeed=-3;
                        gameState.enemyList[i].direction=direction;
                        gameState.enemyList[i].xSpeed=xSpeed;
                    }
                }else{
                addInstaDeathAnimation(i,direction,gameState.scoreCombo);
                }
            }
        }
        }
        if((gameState.enemyList[i].id==MUSHROOM||gameState.enemyList[i].id==FIREFLOWER||gameState.enemyList[i].id==STAR||gameState.enemyList[i].id==ONEUP)&&gameState.enemyList[i].state!=DEAD){
            enemyTileCollision(&gameState.enemyList[i]);
            continue;
        }
        
        if(gameState.enemyList[i].state==SLIDING){
            slideShellAi(i,doCollision);
        }
        if(gameState.enemyList[i].id==GREENPARATROOPAJUMP){
            paratroopaJumpAI(i);
        }
        if(gameState.enemyList[i].state==ALIVE||gameState.enemyList[i].state==SHELL){
            if(gameState.enemyList[i].id==PIRANHAPLANT){
                piranahPlantAi(i);
                continue;
            }
            if(doCollision){
            enemyCollision(&gameState.enemyList[i]);
            }
        }
        if(gameState.enemyList[i].id==LAKITU){
            lakituAi(mario,i);
        }
        if(gameState.enemyList[i].state==ALIVE/*&& gameState.enemyList[i].frames>=1*/){
            //!will need to replace with function that makes enemy hitboxes
            if(gameState.enemyList[i].id==REDKOOPA/*&&doCollision*/){
                edgeDetection(i);
            }

            gameState.enemyList[i].x+=gameState.enemyList[i].xSpeed;
            gameState.enemyList[i].hitBox.x=gameState.enemyList[i].x+2;
            enemyTileCollision(&gameState.enemyList[i]);
            //gameState.enemyList[i].frames=0; i think this is a remnant of a different time in my movement code
            //gameState.enemyList[i].frames++;
        }
    }
}

void enemyGravity(){
    for(int i=0;i<SPECIAL_SLOT+1;i++){
         //SDL_Log("gravity enemy");
         if(gameState.enemyList[i].id==0){
            continue;
         }
         if(gameState.enemyList[i].id==FIREFLOWER){
            continue;
         }
         if(gameState.enemyList[i].id>PLATFORMSTART&&gameState.enemyList[i].id<PLATFORMEND){
            continue;
         }
         if(gameState.enemyList[i].state==DEAD){
            continue;
         }
        int enemyTileX = (int)SDL_floor((gameState.enemyList[i].x / 16.0));
        int enemyTileY = (int)SDL_floor((gameState.enemyList[i].y+gameState.enemyList[i].h) / 16.0);
        //SDL_Log("ety %d",enemyTileY);
        Enemy *enemy = &gameState.enemyList[i];
        if(enemy->layer==BACKGROUND){
            continue;
        }
        if(enemyTileY>14||enemyTileY<0){
            goto gravgoto;
        };
        bool grounded=false;
        SDL_FPoint centerPointF;
        SDL_Point centerPoint;
        
        centerPointF.x=SDL_floor(gameState.enemyList[i].x+(gameState.enemyList[i].w/2));
        centerPointF.y=gameState.enemyList[i].y+gameState.enemyList[i].h;
        centerPoint.x=(int)centerPointF.x;
        centerPoint.y=(int)centerPointF.y;
        SDL_Log("%d center Point,x:%d,Y:%d",i,centerPoint.x,centerPoint.y);
        for(int j = -2;j<3;j++){
            if(enemyTileX+j<0){
                continue;
            }
        if(tileMap[enemyTileY][enemyTileX+j].isFloor){

            if(centerPoint.x>=(enemyTileX+j)*16&&centerPoint.x<(enemyTileX+j)*16+16){//the >= makes the red koopa not fall before turning idk if smb1 did this but before we were 1 pixel short

                if(centerPoint.y >= (enemyTileY*16)&&centerPoint.y<=(enemyTileY*16)+16){

                    grounded=true;
                    gameState.enemyList[i].ySpeed=0;
                    if(enemy->id==STAR||enemy->id==GREENPARATROOPAJUMP){
                        //enemy->grounded=false;
                        grounded=false;
                        enemy->ySpeed=-3;
                    }
                    float offset = enemy->hitBox.y-enemy->y;
                    if(enemy->id!=STAR&&enemy->id!=GREENPARATROOPAJUMP){
                    enemy->y=(enemyTileY*16)-enemy->h+1;
                    enemy->hitBox.y=enemy->y+offset;
                    }
                    if(enemy->id==SPINY&&enemy->state==SHELL){
                        enemy->state=ALIVE;
                    }
                    //SDL_Log("grounded");
                }

            }
        }
    }
    if(grounded==false){
        gravgoto:
        //SDL_Log("not grounded %d",i);
        gameState.enemyList[i].y+=gameState.enemyList[i].ySpeed;
        gameState.enemyList[i].hitBox.y+=gameState.enemyList[i].ySpeed;
        //major issue here diff values for diff enemies

        //this is set hi max impose grav in asm used for most
        if(gameState.enemyList[i].ySpeed>=3){
            gameState.enemyList[i].ySpeed=3;
            continue;//maybe no continue and maybe keep decimal instead of reseting
        }

        if(gameState.enemyList[i].id==STAR||gameState.enemyList[i].id==GREENPARATROOPAJUMP){
            gameState.enemyList[i].ySpeed+=28*subsubpixel;
            continue;
        }
        if(gameState.enemyList[i].id==SPINY&&gameState.enemyList[i].state==SHELL){
            gameState.enemyList[i].ySpeed+=0x20*subsubpixel;
            continue; 
        }
        //if(gameState.enemyList[i].ySpeed>=4){

        //ahhhh this code is so ass they use different grave values its so annoying and move force isnt exactly like float 
        //! note all these need * subsubpixel and are in hex not decimal MOVEFORCES which are weird fixed point decimals sort of but kinda not i think
        //hammer:0x10 maxvel 2  ,star/jumpingparatroopa/podoboo/deadflyincheepcheep/deadbulletbill/deadblooper:0x1c max vel 3,
        //shells/bowser/deadswimmingcheepcheeps and lifts might be 0x0f idk max 2,
        //drop plat 0x7f max 2, normal enemies 0x3d max 3, spinyeggs/fallingplat 0x20 max 3,
        //importan routines SetMdMax SetHiMax ImposeGravity you follow them you find the numbers
        //gameState.enemyList[i].ySpeed+=28*subsubpixel;//0.1875; //pixels//0.4375;
        gameState.enemyList[i].ySpeed+=0x3d * subsubpixel;//standard enemygrav
    }
    }

}

//meta_tile* powerUpPointer; up top
//int powerUpIndex;
void PowerUpAi(){
    if(powerUpIndex==-1){
        return;
    }
    ///if(gameState.enemyList[powerUpIndex].id!=MUSHROOM&&gameState.enemyList[powerUpIndex].id!=FIREFLOWER){
    //    powerUpPointer=NULL;
    //    powerUpIndex=-1;
    //} THIS IS HORRIBLEEEEEEE
    if(powerUpPointer == gameState.bouncingBlock.tile_pointer){
        return;
    }
    //SDL_Log("power pointer %p",powerUpPointer);
    gameState.enemyList[powerUpIndex].w=16;
    gameState.enemyList[powerUpIndex].h=16;
    //gameState.enemyList[powerUpIndex].frames=0;
    if(gameState.enemyList[powerUpIndex].state==DEAD){
        powerUpSpawnAnimation(&gameState.enemyList[powerUpIndex]);
        return;
    }
    if(gameState.enemyList[powerUpIndex].id==MUSHROOM){
        gameState.enemyList[powerUpIndex].x += gameState.enemyList[powerUpIndex].direction;
        gameState.enemyList[powerUpIndex].hitBox.x = gameState.enemyList[powerUpIndex].x+2;
    }
    if(gameState.enemyList[powerUpIndex].id==ONEUP){
        gameState.enemyList[powerUpIndex].x += gameState.enemyList[powerUpIndex].direction;
        gameState.enemyList[powerUpIndex].hitBox.x = gameState.enemyList[powerUpIndex].x+2;
    }
    if(gameState.enemyList[powerUpIndex].id==STAR){
    //    gameState.enemyList[powerUpIndex].y+=gameState.enemyList[powerUpIndex].ySpeed; not sure where its doing this but ok
        gameState.enemyList[powerUpIndex].x += gameState.enemyList[powerUpIndex].direction;
        gameState.enemyList[powerUpIndex].hitBox.x = gameState.enemyList[powerUpIndex].x+2;
    }
   // gameState.enemyList[powerUpIndex].x += gameState.enemyList[powerUpIndex].direction;


}
void SpawnPowerUp(Player *mario,int tileY, int tileX){
    SDL_Log("spawning");
    //for(int i = 0;i<gameState.currentEnemyIndex;i++){
        //if(gameState.enemyList[SPECIAL_SLOT].id==MUSHROOM||gameState.enemyList[SPECIAL_SLOT].id==FIREFLOWER){
            SDL_Log("Destroying enemy");
            DestroyEnemy(SPECIAL_SLOT);
            powerUpPointer=NULL;
            //powerUpIndex=-1;
        //}
    //}
    SDL_FRect select_frect = {
        .w=16,
        .h=16,
        .x=0,
        .y=8,
    };
    gameState.enemyList[SPECIAL_SLOT].id=MUSHROOM;
    if(mario->isBig){
        gameState.enemyList[SPECIAL_SLOT].id=FIREFLOWER;
        select_frect.w=16;
        select_frect.h=16;
        select_frect.x=32;
        select_frect.y=8;
    
    }

    gameState.enemyList[SPECIAL_SLOT].selectFrect=select_frect;
    gameState.enemyList[SPECIAL_SLOT].layer=BACKGROUND;
    gameState.enemyList[SPECIAL_SLOT].w=0;
    gameState.enemyList[SPECIAL_SLOT].h=0;
    gameState.enemyList[SPECIAL_SLOT].x=tileX*16;
    gameState.enemyList[SPECIAL_SLOT].y=tileY*16;
    gameState.enemyList[SPECIAL_SLOT].xSpeed=0;
    gameState.enemyList[SPECIAL_SLOT].ySpeed=0;

    SDL_FRect hitBox={
        .w=13,
        .h=13,
        .x=gameState.enemyList[SPECIAL_SLOT].x+2,
        .y=gameState.enemyList[SPECIAL_SLOT].y,
    };
    gameState.enemyList[SPECIAL_SLOT].hitBox=hitBox;

    gameState.enemyList[SPECIAL_SLOT].mirrored=false;
    gameState.enemyList[SPECIAL_SLOT].state=DEAD;
    gameState.enemyList[SPECIAL_SLOT].direction=Enemy_Right;

    powerUpPointer=&tileMap[tileY][tileX];
    powerUpIndex=SPECIAL_SLOT;//specialslot just for powerups and such
    //gameState.currentEnemyIndex;
    //gameState.currentEnemyIndex++;
}
void SpawnStar(Player *mario,int tileY, int tileX){
            SDL_Log("Destroying enemy");
            DestroyEnemy(SPECIAL_SLOT);
            powerUpPointer=NULL;
    SDL_FRect select_frect = {
        .w=16,
        .h=16,
        .x=106,
        .y=8,
    };
    gameState.enemyList[SPECIAL_SLOT].id=STAR;
    gameState.enemyList[SPECIAL_SLOT].selectFrect=select_frect;
    gameState.enemyList[SPECIAL_SLOT].layer=BACKGROUND;
    gameState.enemyList[SPECIAL_SLOT].w=0;
    gameState.enemyList[SPECIAL_SLOT].h=0;
    gameState.enemyList[SPECIAL_SLOT].x=tileX*16;
    gameState.enemyList[SPECIAL_SLOT].y=tileY*16;
    gameState.enemyList[SPECIAL_SLOT].xSpeed=0;
    gameState.enemyList[SPECIAL_SLOT].ySpeed=0;

    SDL_FRect hitBox={
        .w=13,
        .h=13,
        .x=gameState.enemyList[SPECIAL_SLOT].x+2,
        .y=gameState.enemyList[SPECIAL_SLOT].y,
    };
    gameState.enemyList[SPECIAL_SLOT].hitBox=hitBox;

    gameState.enemyList[SPECIAL_SLOT].mirrored=false;
    gameState.enemyList[SPECIAL_SLOT].state=DEAD;
    gameState.enemyList[SPECIAL_SLOT].direction=Enemy_Right;
    powerUpPointer=&tileMap[tileY][tileX];
    powerUpIndex=SPECIAL_SLOT;
}
void SpawnOneUp(Player *mario,int tileY, int tileX){
    SDL_Log("Destroying enemy");
    DestroyEnemy(SPECIAL_SLOT);
    powerUpPointer=NULL;
    SDL_FRect select_frect = {
        .w=16,
        .h=16,
        .x=0,
        .y=26,
    };
    gameState.enemyList[SPECIAL_SLOT].id=ONEUP;
    
    gameState.enemyList[SPECIAL_SLOT].selectFrect=select_frect;
    gameState.enemyList[SPECIAL_SLOT].layer=BACKGROUND;
    gameState.enemyList[SPECIAL_SLOT].w=0;
    gameState.enemyList[SPECIAL_SLOT].h=0;
    gameState.enemyList[SPECIAL_SLOT].x=tileX*16;
    gameState.enemyList[SPECIAL_SLOT].y=tileY*16;
    gameState.enemyList[SPECIAL_SLOT].xSpeed=0;
    gameState.enemyList[SPECIAL_SLOT].ySpeed=0;

    SDL_FRect hitBox={
        .w=13,
        .h=13,
        .x=gameState.enemyList[SPECIAL_SLOT].x+2,
        .y=gameState.enemyList[SPECIAL_SLOT].y,
    };
    gameState.enemyList[SPECIAL_SLOT].hitBox=hitBox;

    gameState.enemyList[SPECIAL_SLOT].mirrored=false;
    gameState.enemyList[SPECIAL_SLOT].state=DEAD;
    gameState.enemyList[SPECIAL_SLOT].direction=Enemy_Right;

    powerUpPointer=&tileMap[tileY][tileX];
    powerUpIndex=SPECIAL_SLOT;//specialslot just for powerups and such
}
void enemyCleanup(){
    for(int i=0;i<SPECIAL_SLOT;i++){
        if((gameState.enemyList[i].x+gameState.enemyList[i].w)<RcameraPos){
            if(gameState.enemyList[i].id==SCALEPLATFORM){
                ScalePlat *platform = (ScalePlat*)&gameState.enemyList[i];

                if(!((gameState.enemyList[platform->linkedPlat].x+gameState.enemyList[platform->linkedPlat].w)<RcameraPos)){
                    if(gameState.enemyList[platform->linkedPlat].id==SCALEPLATFORM){
                        return;
                    }
                }
            }

            DestroyEnemy(i);
        }
    }
}
void enemyAI(Player *mario){
    moveEnemy(mario);
    PowerUpAi();
    enemyGravity();
    enemyCleanup();
}