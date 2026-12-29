#include "shape.h"
#include <numeric>

const float deg = M_PI / 180;

void handle_input(SDL_Event * e, struct Shape * shape)
    {
        vec3 c = {0,0,0};
        float x,y,z;
        if(e->type == SDL_EVENT_KEY_DOWN)
        {
            switch(e->key.key)
            {
                case SDLK_LEFT: case SDLK_RIGHT: case SDLK_DOWN: case SDLK_UP:
                    if(e->key.key == SDLK_LEFT || e->key.key == SDLK_RIGHT)
                    {
                        y = (e->key.key == SDLK_LEFT ? -deg : deg);
                    }
                    else if(e->key.key == SDLK_DOWN || e->key.key == SDLK_UP)
                    {
                        x = (e->key.key == SDLK_DOWN ? -deg : deg);
                    }
                    c = shape->centroid;
                    for(voxel& p : shape->points)
                    {
                        p.x -= c.x;
                        p.y -= c.y;
                        p.z -= c.z;
                        rotatePoint(p, x, y, 0);
                        p.x += c.x;
                        p.y += c.y;
                        p.z += c.z;
                    }
                break;
                
                case SDLK_C:
                    for(voxel& p : shape->points)
                    {
                        int r,g,b;
                        r = (p.color.b == 255 ? 255 : 0);
                        g = (p.color.r == 255 ? 255 : 0);
                        b = (p.color.g == 255 ? 255 : 0);

                        p.color.r = r;
                        p.color.g = g;
                        p.color.b = b;


                    }

                break;

                case SDLK_ESCAPE://escape to exit
                    SDL_Quit();
                    exit(0);
                break;

                default:
                break;
            }
        }
        else if(e->type == SDL_EVENT_QUIT)
        {
            SDL_Quit();
            exit(0);
        }
    }