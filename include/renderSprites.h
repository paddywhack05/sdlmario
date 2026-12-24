#ifndef RENDERSPRITES_H_
#define RENDERSPRITES_H_

void RenderSprites(SDL_Renderer *renderer,int layer);
void renderFireBalls(SDL_Renderer *renderer);
void getEnemySelectFrect(int id,SDL_FRect *selectFrect);
#endif