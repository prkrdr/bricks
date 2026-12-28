#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>

const int width = 640;
const int height = 480;
const int scale = 2;

class Screen{
    SDL_Event e;
    SDL_Window * window;
    SDL_Renderer * renderer;
    std::vector<SDL_FPoint> points;
    public:
    Screen()
    {
        SDL_Init(SDL_INIT_VIDEO);
        SDL_CreateWindowAndRenderer("bricks",width * scale,height * scale, 0, &window, &renderer);
        SDL_SetRenderScale(renderer,scale,scale);
    }

    void pixel(float x, float y)
    {
        struct SDL_FPoint p;
        p.x = x;
        p.y = y;
        points.push_back(p);
    }
    
    void show()
    {
        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        for(struct SDL_FPoint point : points)
        {
            SDL_RenderPoint(renderer,point.x,point.y);
        }
        SDL_RenderPresent(renderer);
    }

    void clear()
    {
        points.clear();
    }

    void input()
    {
        while(SDL_PollEvent(&e))
        {
            if(e.type == SDL_EVENT_QUIT)
            {
                SDL_Quit();
                exit(0);
            }
        }
    }
};