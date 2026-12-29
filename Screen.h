#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>

const int width = 600;
const int height = width/2;
const int scale = 2;

struct color
    {
        int r,g,b,a;
    };
struct point
    {
        float x,y;
        int r,g,b,a;
    };

class Screen{
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event e;
    std::vector<struct point> points;
    public:

    SDL_Event * eptr;

    Screen()
    {
        SDL_Init(SDL_INIT_VIDEO);
        SDL_CreateWindowAndRenderer("bricks",width*scale,height*scale, 0, &window, &renderer);
        SDL_SetRenderScale(renderer,scale,scale);
    }
    void pixel(float x, float y,struct color c)
    {
        struct point p;
        p.x = x;
        p.y = this->getHeight() - y;//flip y over the halfway point because y is measured from the top corner
        p.r = c.r;
        p.g = c.g;
        p.b = c.b;
        p.a = c.a;
        points.push_back(p);
    }
    
    void show()
    {
        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        for(struct point p : points)
        {
            SDL_SetRenderDrawColor(renderer,p.r,p.g,p.b,p.a);
            SDL_RenderPoint(renderer,p.x,p.y);
        }
        SDL_RenderPresent(renderer);
    }

    void clear()
    {
        points.clear();
    }

    void input()
    {
        SDL_PollEvent(eptr);
    }

    int getHeight(){return height;}
    int getWidth(){return width;}
};