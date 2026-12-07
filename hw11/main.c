#include <stdio.h>
#include <SDL2/SDL.h>


#define COLS (18)
#define ROWS (14)
#define WIN_W (720)
#define WIN_H (624)
#define COLOR (100)
#define NO (-1)

/*
 * This function initializes the SDL window, creates the
 * renderer and creates an event loop to keep the window opened
 * and listen for user input to close he window.
 * It also shuts down the window upon receiving a closing
 * signal.
 */

int main(int argc, char *argv[]) {
  fflush(stderr);
  fflush(stdout);
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fprintf(stderr, "SDL_Error: %s\n", SDL_GetError());
    return 1;
  }

  // create the window

  SDL_Window *window = SDL_CreateWindow("BomberSub!",
                                        SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED,
                                        WIN_W, WIN_H,
                                        SDL_WINDOW_SHOWN);
  if (window == NULL) {
    fprintf(stderr, "SDL_Error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }
  printf("Created window! Press CTRL + C to exit.\n");

  // create renderer

  SDL_Renderer *renderer = SDL_CreateRenderer(
    window, NO, SDL_RENDERER_ACCELERATED |
                SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL) {
    fprintf(stderr, "SDL_Error: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  // main event loop to keep the window open and responsive

  int running = 1;

  while (running) {
    SDL_Event event = {0};

    // poll events from the queue

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = 0;
      }

      SDL_SetRenderDrawColor(renderer, COLOR, COLOR, COLOR, COLOR);
      SDL_RenderClear(renderer);
      SDL_RenderPresent(renderer);
     }
  }

  // cleanup and shut down

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
} /* main() */
