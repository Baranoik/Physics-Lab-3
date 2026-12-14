#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "physics.h"

void draw_body(SDL_Renderer* screen, Body body){
  SDL_Rect rect = {int(body.x*2), int(body.y*2), int(body.size*2), int(body.size*2)};
  SDL_RenderFillRect(screen, &rect);
}

int main(){
  SDL_SetMainReady();
  if(SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
  SDL_Window* window = SDL_CreateWindow("1 Discrete   2 CCD   3 Multi-rate   4 All 240", 50, 50, 1100, 360, 0);
  if(!window) return 1;
  SDL_Renderer* screen = SDL_CreateRenderer(window, -1, 0);
  if(!screen) return 1;

  Scene scene;
  int mode = DISCRETE;
  int frame = 0;
  bool run = true;
  while(run){
    SDL_Event event;
    while(SDL_PollEvent(&event)){
      if(event.type == SDL_QUIT) run = false;
      if(event.type == SDL_KEYDOWN){
        int key = event.key.keysym.sym;
        if(key >= SDLK_1 && key <= SDLK_4){
          mode = key - SDLK_0;
          frame = 0;
        }
      }
    }

    if(frame == 0) scene = Scene();
    SDL_SetRenderDrawColor(screen, 13, 25, 43, 255);
    SDL_RenderClear(screen);
    SDL_SetRenderDrawColor(screen, 255, 255, 255, 255);
    for(auto wall : scene.walls) draw_body(screen, wall);
    SDL_SetRenderDrawColor(screen, 70, 220, 210, 255);
    for(auto body : scene.slow) draw_body(screen, body);
    for(auto block : scene.stack) draw_body(screen, block);
    SDL_SetRenderDrawColor(screen, 255, 165, 0, 255);
    for(auto body : scene.fast) draw_body(screen, body);
    SDL_RenderPresent(screen);

    SDL_Delay(150);
    scene.next_frame(mode);
    frame++;
    if(frame > 30) frame = 0;
  }
  SDL_DestroyRenderer(screen);
  SDL_DestroyWindow(window);
  SDL_Quit();
}
