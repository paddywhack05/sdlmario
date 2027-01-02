#include<SDL3/SDL.h>
#include "../include/game.h"
#include"../include/constants.h"
#include"../include/level.h"
#include"../include/tiles.h"
#include "../include/enemy.h"
meta_tile** tileMap=NULL;
Uint8 **enemyMap=NULL;
int rows=15;
int cols=211;
void freeMap(meta_tile **tileMap){
    for(int i=0;i<rows;i++){
        if(tileMap[i]==NULL)return;
        SDL_free(tileMap[i]);
    }
}
void freeEnemyMap(Uint8 **tileMap){
    for(int i=0;i<rows;i++){
        if(tileMap[i]==NULL)return;
        SDL_free(tileMap[i]);
    }
}
void loadcols(meta_tile **tileMap){
    for (int i = 0; i < rows; i++)
    {
        tileMap[i]=SDL_calloc(cols,sizeof(meta_tile));
        if(tileMap[i]==NULL){
            SDL_Log("ERR");
            SDL_Quit();
        }
    }
}
void loadEnemyMap(){
    Uint8 **newEnemyMap = SDL_malloc(sizeof(Uint8*)*(rows));

    for(int j = 0; j < (rows);j++){
        newEnemyMap[j]=SDL_calloc(cols,sizeof(Uint8));
    }

    for(int i = 0;i<rows;i++){
        for (int j = 0; j < cols; j++)
        {

        
        if(i==8&&j==2){
        //    newEnemyMap[i][j]=SMALLRAILPLATFORMU;
        }
        if(i==5&&j==8){
        //    newEnemyMap[i][j]=SMALLRAILPLATFORMD;
        }
        if(i==9&&j==23){
        //    newEnemyMap[i][j]=GREENPARATROOPAJUMP;
        }

            if(i==3&&j==10){
                newEnemyMap[i][j]=LAKITU;
            }
            if(i==0&&j==25){
                newEnemyMap[i][j]=SPINY;
            }
            if(i==0&&j==5){
            newEnemyMap[i][j]=GOOMBA;        
            }
            if(i==9&&j==7){
                newEnemyMap[i][j]=PIRANHAPLANT;
            }
            if(i==6&&j==35){
            newEnemyMap[i][j]=GOOMBA;
            }
            if(i==12&&j==13){
            newEnemyMap[i][j]=GOOMBA;
            }

            if(i==(height/16)-3&&j==98){
            newEnemyMap[i][j]=BUZZYBEATLE;
            }
            if(i==4&&j==4){
               newEnemyMap[i][j] = YPLATFORMU;
            }
            if((i==(height/16)-3&&j==58)){
                newEnemyMap[i][j]=THREEGOOMBAS;
            }
            if(i==(height/16)-3&&j==78){
            newEnemyMap[i][j]=REDKOOPA;
            }

        }
    }
    if(enemyMap!=NULL){
        freeEnemyMap(enemyMap);
        SDL_free(enemyMap);
    }
    enemyMap = newEnemyMap;
}
void loadmap(){
    meta_tile **newMap = SDL_malloc(sizeof(meta_tile*)*rows);
    if(newMap==NULL){
        SDL_Log("ERR");
        SDL_Quit();
    }
    loadcols(newMap);

    loadEnemyMap();

for(int i = 0;i<rows;i++){
    for (int j = 0; j < cols; j++)
    {
        if(i == height / 16 - 2||i == height / 16 - 1){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }
        if(i == height / 16 - 4 &&j>20 && j<25){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }
        if((i == height / 16 - 4 && j==35 )|| (i == height / 16 - 4 &&j==37 )|| (i == height / 16 - 4 &&j==40) || (i == height / 16 - 4 &&j==41)){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }
        /*if((i <= height / 16 - 3&&i>=7) &&j==12){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }*/
//Cloud
        if(i==3&&j==6){
        newMap[i][j]=pLevelTiles[CLOUDTL];
        }
        if(i==3&&j==7){
        newMap[i][j]=pLevelTiles[CLOUDTM];
        }
        if(i==3&&j==8){
        newMap[i][j]=pLevelTiles[CLOUDTR];
        }
        if(i==4&&j==6){
        newMap[i][j]=pLevelTiles[CLOUDBL];
        }
        if(i==4&&j==7){
        newMap[i][j]=pLevelTiles[CLOUDBM];
        }
        if(i==4&&j==8){
        newMap[i][j]=pLevelTiles[CLOUDBR];
        }

        if(i==6&&j>30&&j<40){
        newMap[i][j]=pLevelTiles[COIN];
        }
        if(i == 7&&j>30&&j<40){
        newMap[i][j]=pLevelTiles[BRICKBLOCK];
        }
        if(i==4&&j==33){
        newMap[i][j]=pLevelTiles[POWERQUESTIONBLOCK];
        }
        if(i==6&&j==35){
        //newMap[i][j]=pLevelTiles[GOOMBA];
        }
        if((i==8&&j==25)||(i==8&&j==27)){
        newMap[i][j]=pLevelTiles[COINQUESTIONBLOCK];
        }
        if((i==8&&j==26)||(i==8&&j==28)||(i==8&&j==29)){
        newMap[i][j]=pLevelTiles[COINQUESTIONBLOCK];
        }
        if((i==13&&j==7)||(i==13&&j==8)){
        newMap[i][j]=pLevelTiles[COIN];
        }
        if((i==11&&j==14)||(i==11&&j==15)){
        newMap[i][j]=pLevelTiles[COIN];
        }
        if((i==(height/16)-3&&j==58)||(i==(height/16)-3&&j==60)){
        //newMap[i][j]=pLevelTiles[GOOMBA];
        }
        if(i==(height/16)-3&&j==78){
        //newMap[i][j]=pLevelTiles[REDKOOPA];
        }
        if((i==(height/16)-2||i==(height/16)-1) && j==73){
            memset(&newMap[i][j],0,sizeof(meta_tile));
        }
        if((i==(height/16)-2||i==(height/16)-1) && j==80){
            memset(&newMap[i][j],0,sizeof(meta_tile));
        }
        if(i==(height/16)-3&&j==98){
        //newMap[i][j]=pLevelTiles[BUZZYBEATLE];
        }
        if(i == height / 16 - 3 &&j==52){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }
        if(i == height / 16 - 3 &&j==62){
        newMap[i][j]=pLevelTiles[GROUNDBLOCK];
        }
        if(i==height / 16 -6 && j>70 &&j<85){
        newMap[i][j]=pLevelTiles[COIN];
        }
        if(i==height / 16 -5 && j>70 &&j<85){
        newMap[i][j]=pLevelTiles[FULLBRICKBLOCK];
        }
        if(i==8&&j==50){
        newMap[i][j]=pLevelTiles[STARQUESTIONBLOCK];
        }
        if(i==11&&j==90){
        newMap[i][j]=pLevelTiles[PIPELEFTBOTTOM];
        }
        if(i==11&&j==91){
        newMap[i][j]=pLevelTiles[PIPERIGHTBOTTOM];
        }
        if(i==10&&j==90){
        newMap[i][j]=pLevelTiles[PIPELEFTTOP];
        }
        if(i==10&&j==91){
        newMap[i][j]=pLevelTiles[PIPERIGHTTOP];
        }
        if(i==height / 16 -5 && j==75){
        newMap[i][j]=pLevelTiles[POWERUPFULLBLOCK];
        }
        if(j==4||j==5||j==6){
        //newMap[i][j]=pLevelTiles[0];   
        }
        if(i>1&&j==2){
            //newMap[i][j]=pLevelTiles[PULLEYLEFT];
            newMap[i][j]=pLevelTiles[PULLEYROPE];
        }
        if(i>1&&j==8){
            //newMap[i][j]=pLevelTiles[PULLEYRIGHT];
            newMap[i][j]=pLevelTiles[PULLEYROPE];
        }
        if((j>2&&j<8)&&i==2){
        //newMap[i][j]=pLevelTiles[PULLEYMIDDLE]; 
        }
        /*
        if(i==8&&j==5){
        newMap[i][j]=pLevelTiles[MULTICOINBLOCK];
        }
        if(i==11&&j==2){
            newMap[i][j]=pLevelTiles[BOWSERBRIDGE];
        }
        if(i==8&&j==5){
        newMap[i][j]=pLevelTiles[CORAL];
        }
        if(i==9&&j==5){
        newMap[i][j]=pLevelTiles[TREELEAVEBIGTOP];
        }
        if(i==10&&j==5){
        newMap[i][j]=pLevelTiles[SIDEPIPETOP];
        }
        */
/*
// !BIGHILL
        if(i==10&&j==6){
        newMap[i][j]=pLevelTiles[HILLSLOPELEFT];            
        }
        if(i==10&&j==7){
        newMap[i][j]=pLevelTiles[HILLHOLELEFT];            
        }
        if(i==9&&j==7){
        newMap[i][j]=pLevelTiles[HILLSLOPELEFT];            
        }
        if(i==10&&j==8){
        newMap[i][j]=pLevelTiles[HILLMIDDLE];            
        }
        if(i==9&&j==8){
        newMap[i][j]=pLevelTiles[HILLHOLELEFT];        
        }
        if(i==8&&j==8){
        newMap[i][j]=pLevelTiles[HILLPEAK];        
        }
        if(i==10&&j==9){
        newMap[i][j]=pLevelTiles[HILLHOLERIGHT];        
        }
        if(i==9&&j==9){
        newMap[i][j]=pLevelTiles[HILLSLOPERIGHT];        
        }
        if(i==10&&j==10){
        newMap[i][j]=pLevelTiles[HILLSLOPERIGHT];            
        }
        */
       //!normal pipe
       /* if(i==11&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTBOTTOM];
        }
        if(i==12&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTBOTTOM];
        }
        if(i==11&&j==7){
        newMap[i][j]=pLevelTiles[PIPELEFTBOTTOM];
        }
        if(i==12&&j==7){
        newMap[i][j]=pLevelTiles[PIPELEFTBOTTOM];
        }
        if(i==10&&j==7){
        newMap[i][j]=pLevelTiles[PIPELEFTTOP];
        }
        if(i==10&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTTOP];
        }
        if(i==9&&j==2){
        newMap[i][j]=pLevelTiles[ONEUPBLOCK];
        }
        if(i==9&&j==3){
        newMap[i][j]=pLevelTiles[INVCOINBLOCK];
        }*/
        /*
        //!SIDEPIPE
        if(i==10&&j==5){
        newMap[i][j]=pLevelTiles[SIDEPIPETOP];
        }
        if(i==11&&j==5){
        newMap[i][j]=pLevelTiles[SIDEPIPEBOTTOM];
        }
        if(i==10&&j==6){
        newMap[i][j]=pLevelTiles[SIDEPIPEMIDDLETOP];
        }
        if(i==11&&j==6){
        newMap[i][j]=pLevelTiles[SIDEPIPEMIDDLEBOTTOM];
        }
        if(i==10&&j==7){
        newMap[i][j]=pLevelTiles[SIDEPIPECONNECTORTOP];
        }
        if(i==11&&j==7){
        newMap[i][j]=pLevelTiles[SIDEPIPECONNECTORBOTTOM];
        }
        if(i==10&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTBOTTOM];
        }
        if(i==11&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTBOTTOM];
        }
        if(i==9&&j==7){
        newMap[i][j]=pLevelTiles[PIPELEFTTOP];
        }
        if(i==9&&j==8){
        newMap[i][j]=pLevelTiles[PIPERIGHTTOP];
        }
        */
        
    }
}
if(tileMap!=NULL){
    freeMap(tileMap);
    SDL_free(tileMap);
}
tileMap = newMap;
//return tileMap;
}
char *getNum(char currentChar){
static char rowBuffer[10]={0};
static Uint8 index=0;
if(index==9){
    return NULL;
}
if(currentChar=='\n'/*||currentChar<'0'||currentChar>'9'*/){
    SDL_Log("num %s",rowBuffer);
    index=0;
    return &rowBuffer[0];
}else{
rowBuffer[index]=currentChar;
rowBuffer[index+1]='\0';
index++;
return NULL;
}
}
char *getNumBlockData(char currentChar){
static char rowBuffer[10]={0};
static Uint8 index=0;
if(currentChar=='\n'||currentChar<'0'||currentChar>'9'){
    SDL_Log("num %s",rowBuffer);
    index=0;
    return &rowBuffer[0];
}else{
rowBuffer[index]=currentChar;
rowBuffer[index+1]='\0';
index++;
return NULL;
}
}
void loadLevelFile(const char *path){
    //path freed after function
        size_t size;
    void *data = SDL_LoadFile(path,&size);
    if(data==NULL){
        SDL_Log("%s",SDL_GetError());
        char * defaultPath = SDL_malloc(PATHLEN);
        SDL_snprintf(defaultPath,PATHLEN,"%slevels/0-0.txt",SDL_GetBasePath());//load this incase of error
        data = SDL_LoadFile(defaultPath,&size);
    }
    //SDL_free(path); dont own this
    //path=NULL;
    if(data==NULL){
        SDL_Log("files broken");
        return;
    }
    char *stringData = (char *)data;
    //SDL_Log("%s",stringData);
    for(size_t i=0;i<(size);i++){
        //SDL_Log("%c",stringData[i]);
    }

    //int rows=15; line 0
    //int cols=211; line 1
    //gameState.levelPallete=CASTLE; line 2
    //gameState.worldType=CASTLE; line 3
    //gameState.specialPallete=NONE_SPECIAL; line 4
    //gameState.backgroundColor=tileColor; line 5
    int lineNumHeaderData=0;
    //int mapRow=0;

    int fileRow=0;
    int fileCol=0;
    int fileLevelPallete=0;
    int fileWorldType=0;
    int fileSpecialPallete=0;
    int fileBgIndex = 0;
    
    char *string;
    size_t mapDataStart=0;
for(size_t i = 0;i<size;i++){
    switch (lineNumHeaderData)
    {
    case 0:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileRow = SDL_atoi(string);
            lineNumHeaderData++;
        }
        break;
    case 1:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileCol = SDL_atoi(string);
            lineNumHeaderData++;
        }
        break;  
    case 2:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileLevelPallete = SDL_atoi(string);
            lineNumHeaderData++;
        }
        break;
    case 3:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileWorldType = SDL_atoi(string);
            lineNumHeaderData++;
        }
        break;
    case 4:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileSpecialPallete = SDL_atoi(string);
            lineNumHeaderData++;
        }
        break;
    case 5:
        string = getNum(stringData[i]);
        if(string==NULL){
            continue;
        }else{
            fileBgIndex = SDL_atoi(string);
            mapDataStart=i+1;
            goto headerDone;
            //lineNumHeaderData++;
        }
        break;
    }
}
headerDone:
SDL_assert(lineNumHeaderData == 5 && fileRow > 0 && fileCol > 0);
    SDL_Log("file row:%d",fileRow);
    SDL_Log("file col:%d",fileCol);
    SDL_Log("file LevelPallete:%d",fileLevelPallete);
    SDL_Log("file fileWorldType:%d",fileWorldType);
    SDL_Log("file SpecialPallete:%d",fileSpecialPallete);
    SDL_Log("file fileBgIndex:%d",fileBgIndex);//idek
    rows=fileRow;
    cols=fileCol;
    gameState.levelPallete=fileLevelPallete;
    gameState.worldType=fileWorldType;
    gameState.specialPallete=fileSpecialPallete;
    if(fileBgIndex==0){
    gameState.backgroundColor=bgColor;
    }else{
        gameState.backgroundColor=tileColor;
    }

    meta_tile **newMap = SDL_malloc(sizeof(meta_tile*)*rows);
    
    loadcols(newMap);
    int blockId=-1;
    int rlMultiplier=1;
    int mapRow=0;
    int mapCol=0;

    int enemyMapDataStart=0;

    for(size_t i = mapDataStart;i<size;i++){
        if(stringData[i]=='e'){
            size_t nextIndex = i;
            while(stringData[nextIndex]!='\n'){//search because sometimes its \r\n like on windows
                if(nextIndex<size){
                    break;
                }
                nextIndex++;
            }
            enemyMapDataStart=nextIndex+1;
            break;
        }
        if(stringData[i]=='\0'){
            break;
        }
        if(stringData[i]=='\n'){
            //SDL_assert(mapCol==cols);
            mapRow++;
            mapCol=0;
            continue;
        }
        char *currentNumString = getNumBlockData(stringData[i]);
        if(currentNumString==NULL){
            continue;
        }
        if(stringData[i]==':'){
            continue;
        }
        if(stringData[i]=='*'){
            blockId = SDL_atoi(currentNumString);
        }
        if(stringData[i]==','){
            if(blockId==-1){
            blockId = SDL_atoi(currentNumString);
            }else{
                rlMultiplier = SDL_atoi(currentNumString);
            }
            for(int j = mapCol; j < mapCol+rlMultiplier;j++){//run length encode
                newMap[mapRow][j] = pLevelTiles[blockId];
            }
            mapCol+=rlMultiplier;
            blockId=-1;
            rlMultiplier=1;
        }

    }
    SDL_assert(mapRow == rows);
    Uint8 **newEnemyMap = SDL_malloc(sizeof(Uint8*)*(rows));

    for(int j = 0; j < (rows);j++){
        newEnemyMap[j]=SDL_calloc(cols,sizeof(Uint8));
    }
    //goto skipeBull;
    mapRow=0;
    mapCol=0;
    for(size_t i = enemyMapDataStart;i<size;i++){
        if(stringData[i]=='e'||stringData[i]=='\r'){//\r incase some one is using a windows text editor
            continue;
        }
        if(stringData[i]=='\0'){
            break;
        }
        if(stringData[i]=='\n'){
            if(mapCol==0){//break it on windows works on linux break it on linux works on windows so maybe this will fix it
                continue;
            }
            mapRow++;
            mapCol=0;
            if(mapRow>=15){
                goto endELoop;
            }
            continue;
        }
        char *currentNumString = getNumBlockData(stringData[i]);
        if(currentNumString==NULL){
            continue;
        }
        if(stringData[i]=='*'){
            blockId = SDL_atoi(currentNumString);
        }
        if(stringData[i]==','){
            if(blockId==-1){
            blockId = SDL_atoi(currentNumString);
            }else{
                rlMultiplier = SDL_atoi(currentNumString);
            }
            SDL_assert(mapRow >= 0 && mapRow < rows);
            SDL_assert(mapCol >= 0 && mapCol + rlMultiplier <= cols);
            SDL_assert(blockId >= 0 && blockId < LEVELTILE_MAX);
            for(size_t j = mapCol; j < mapCol+rlMultiplier;j++){//run length encode
                newEnemyMap[mapRow][j] = blockId;
            }
            mapCol+=rlMultiplier;
            blockId=-1;
            rlMultiplier=1;
        }

    }
    endELoop:
    if(data!=NULL){
        SDL_free(data);
        data=NULL;
    }
    if(tileMap!=NULL){
        freeMap(tileMap);
        SDL_free(tileMap);
    }
    tileMap=newMap;

    if(enemyMap!=NULL){
        freeEnemyMap(enemyMap);
        SDL_free(enemyMap);
    }
    enemyMap = newEnemyMap;
}
void loadLevel(int level,int world){
        //loadmap();
        //return;
    gameState.level=level;
    gameState.world=world;
    char *levelPath = SDL_malloc(PATHLEN);
    if(level==1&&world==1){
    SDL_snprintf(levelPath,PATHLEN,"%slevels/%d-%d-real.txt",SDL_GetBasePath(),world,level);
    }else{
        SDL_snprintf(levelPath,PATHLEN,"%slevels/%d-%d.txt",SDL_GetBasePath(),world,level);
    }
    loadLevelFile(levelPath);
    SDL_free(levelPath);
}
void SDLCALL loadLevelFromDialogCallBack(void *userdata, const char * const *filelist, int filter){
    SDL_Log("call returned, %s",*filelist);
    bool *toggle = (bool *)userdata;
    *toggle=false;

    if(*filelist==NULL){
        //gameState.menuMode=ONEPLAYER; not needed only resets menu cursor
        gameState.inMenu=true;
        return;
    }

    char * levelPath = SDL_strdup(*filelist);
    loadLevelFile(levelPath);
    //gameState.menuMode=ONEPLAYER;//manageInput is run if in the menu make that false and the game freezes not in ONEPLAYER until this callback
    gameState.inMenu=true;
}
void mapToLevelData(const char *path){
    size_t totalSize = ((((rows*cols)*2)*2)*3)+10;//the size is idk the biggest possible is all 3 digit nums which are represented as 111, so 4 chars total this is stupid
    char *LevelText = SDL_calloc(totalSize,sizeof(char));
    size_t curChar=0;
    SDL_Log("got past allocate");
    //make header
    //int rows=15; line 0
    //int cols=211; line 1
    //gameState.levelPallete=CASTLE; line 2
    //gameState.worldType=CASTLE; line 3
    //gameState.specialPallete=NONE_SPECIAL; line 4
    //gameState.backgroundColor=tileColor; line 5
    curChar += SDL_snprintf(LevelText,100,"%d\n%d\n%d\n%d\n%d\n%d\n",rows,cols,gameState.levelPallete,gameState.worldType,gameState.specialPallete,0);
    //do level data
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            //tileMap[i][j].tile_type;
            curChar +=SDL_snprintf(&LevelText[curChar],10,"%d,",tileMap[i][j].tile_type);
        }
        curChar += SDL_snprintf(&LevelText[curChar],10,"\n");
        //SDL_Log("i %d",i);
    }
    //enemy start
    LevelText[curChar]='e';curChar++;LevelText[curChar]='\n';
    curChar++;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            //tileMap[i][j].tile_type;
            curChar +=SDL_snprintf(&LevelText[curChar],10,"%d,",enemyMap[i][j]);
        }
        curChar += SDL_snprintf(&LevelText[curChar],10,"\n");
        //SDL_Log("i %d",i);
    }
    //char *levelPath = SDL_malloc(1024);
    //SDL_snprintf(levelPath,1024,"%slevels/0-55.txt",SDL_GetBasePath());no change
    SDL_IOStream *file = SDL_IOFromFile(path,"w");
    SDL_WriteIO(file,LevelText,(curChar*sizeof(char))-sizeof(char));
    SDL_CloseIO(file);
    SDL_free(LevelText);
}