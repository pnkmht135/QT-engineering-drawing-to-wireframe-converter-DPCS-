#include "renderer.h"
#include "structs.h"
#define SDL_MAIN_HANDLED
// #include <C:/libs/SDL2-devel-2.30.8-VC/SDL2-2.30.8/include/SDL.h>
#include <SDL2/SDL.h>
#include <stdlib.h>

void draw_line(SDL_Renderer *renderer, struct Vertex_2d p1, struct Vertex_2d p2) {
    SDL_RenderDrawLine(renderer, p1.coords[0], p1.coords[1], p2.coords[0], p2.coords[1]);
}

void draw_circle(SDL_Renderer *renderer, struct Vertex_2d center, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w; // Horizontal offset
            int dy = radius - h; // Vertical offset
            if ((dx * dx + dy * dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, center.coords[0] + dx, center.coords[1] + dy);
                SDL_RenderDrawPoint(renderer, center.coords[0] - dx, center.coords[1] + dy);
                SDL_RenderDrawPoint(renderer, center.coords[0] + dx, center.coords[1] - dy);
                SDL_RenderDrawPoint(renderer, center.coords[0] - dx, center.coords[1] - dy);
            }
        }
    }
}


int main(int argv, char** args){
    struct Vertex_2d p1;
    struct Vertex_2d p2;

    p1.coords[0]=100;
    p1.coords[1]=100;
    p2.coords[0]=500;
    p2.coords[1]=500;

    struct Vertex_2d vertices[2]={p1,p2};
    int vertex_count = 0;

    SDL_Init(SDL_INIT_VIDEO);

    int WINDOW_WIDTH=960;
    int WINDOW_HEIGHT=540;


    SDL_Window *window = SDL_CreateWindow("SDL Example", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (vertex_count < 2) {
                    vertices[vertex_count].coords[0] = event.button.x;
                    vertices[vertex_count].coords[1] = event.button.y;
                    vertex_count++;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue background
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black color for lines and points
        for (int i = 0; i < vertex_count; i++) {
            draw_circle(renderer, vertices[i], 4); // Draw circles at vertices
            if (i > 0) {
                draw_line(renderer, vertices[i - 1], vertices[i]); // Draw lines between vertices
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

return 0;
}