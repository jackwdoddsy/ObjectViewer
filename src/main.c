#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <math.h>
#include "meshdata.h"

typedef struct {
    double x;
    double y;
} vec2d;

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

const int WIDTH = 1000;
const int HEIGHT = 1000;

bool init();

void drawPoint(vec2d p);

void drawLine(vec2d p1, vec2d p2);

void clear();

vec2d project(vec3d p);

vec3d translate_z(vec3d p, double dz);

vec3d rotate(vec3d p, double angle);

vec2d screen(vec2d p);

int main(){
    
    if(init()){
        printf("failed to init\n");
        exit(1);
    }

    bool running = true;
    SDL_Event event;
    
    int FPS = 60;
    int start;
    int time;

    double dz = 1;

    double angle = 0;

    while(running){
        start = SDL_GetTicks();
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_QUIT:
                      running = false;
                      break;
            }
        }
        clear();
        
        double dt = 1/(double)FPS;
        //dz+=1*dt;
        angle+=0.5*M_PI*dt;
        for(int i = 0; i < 326; i++){
            //drawPoint(screen(project(translate_z(rotate(vs[i], angle), dz))));
        }
        for(int i = 0; i < 626; i++){
            for(int f = 0; f < 3; f++){
                vec3d p1 = vs[fs[i][f]];
                vec3d p2 = vs[fs[i][(f+1)%3]];
                drawLine(
                        screen(project(translate_z(rotate(p1, angle), dz))),
                        screen(project(translate_z(rotate(p2, angle), dz)))
                        );
            }
        }
        SDL_RenderPresent(renderer);
        time = SDL_GetTicks() - start;
        if(time < 1000/FPS)
            SDL_Delay(1000/FPS-time);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    printf("ENDING\n");
    return 0;
}

void drawLine(vec2d p1, vec2d p2){
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderDrawLine(renderer, p1.x, p1.y, p2.x, p2.y); 
}   

vec3d rotate(vec3d p, double angle){
    double c = cos(angle);
    double s = sin(angle);
    return (vec3d){p.x*c-p.z*s, p.y, p.x*s+p.z*c};
}

vec3d translate_z(vec3d p, double dz){
    vec3d new;
    new.x = p.x;
    new.y = p.y;
    new.z = p.z + dz;
    return new;
}

vec2d project(vec3d p){
    vec2d ss;
    ss.x = p.x/p.z;
    ss.y = p.y/p.z;
    return ss;
}

void clear(){
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
}

vec2d screen(vec2d p){
    return (vec2d){
        (p.x+1)/2*WIDTH, 
        (1-(p.y+1)/2)*HEIGHT
    };
}

void drawPoint(vec2d p){
    int size = 4;
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_Rect r;
    r.x = (int)p.x-size/2;
    r.y = (int)p.y-size/2;
    r.w = size;
    r.h = size;
    SDL_RenderDrawRect(renderer, &r);
}

bool init(){
    if((SDL_Init(SDL_INIT_EVERYTHING) == -1)) return true;
    window = SDL_CreateWindow("Window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, 0);
    if(!renderer) return true;
    return false;
}
