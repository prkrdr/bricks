#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <algorithm>
#include <iterator>
#include <iostream>


const int width = 600;
const int height = width/2;
const int scale = 2;

#define BG_COLOR 182 , 84 , 84 , 255

struct color
    {
        int r,g,b,a;
    };
struct point
    {
        float x,y;
        int r,g,b,a;
    };
struct quad
    {
        float vert_coords[8];
        int inds[6];
        int nv,ni;
        color c;
    };
struct text
    {
        char * words;
        float size;
        float x,y;
        struct color c;
    };

class Screen{
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event e;
    std::vector<struct point> points;
    std::vector<struct quad> surfaces;
    std::vector<text> texts;
    public:

    SDL_Event * eptr;

    Screen()
    {
        SDL_Init(SDL_INIT_VIDEO);
        SDL_CreateWindowAndRenderer("bricks",width*scale,height*scale, 0, &window, &renderer);
        SDL_SetRenderScale(renderer,scale,scale);
    }
    void drawPixel(float x, float y,struct color c)
    {
        struct point p;
        p.x = x;
        p.y = this->getHeight() - y;//flip y over the halfway point because y is measured from the top corner
        p.r = c.r; p.g = c.g; p.b = c.b; p.a = c.a;
        points.push_back(p);
    }

    //draw a face between provided points
    //inds is a list of verticies of the triangles that make up the face
    void drawFace(float * verts, int nv, int * inds, int ni, color * col)
    {
        quad q;
        int h = this->getHeight();
        for(int i = 0; i < nv*2; i+=2)
        {
            q.vert_coords[i] = verts[i];
            q.vert_coords[i+1] = h - verts[i+1];
        }
        for(int i = 0; i < ni; i++)
        {
            q.inds[i] = inds[i];
        }

        q.nv = nv;
        q.ni = ni;

        q.c = *col;

        surfaces.push_back(q);
    }

    void drawText(char * words, int len, float x, float y, float size, color c)
    {
        text t;
        int i = 0;
        t.words = words;
        t.x = x-(len*4);
        t.y = this->getHeight()-y;
        t.size = size;
        t.c = c;
        texts.push_back(t);
    }
    
    void show()
    {
        SDL_SetRenderDrawColor(renderer,BG_COLOR);
        SDL_RenderClear(renderer);
        for(struct quad q: surfaces)
        {
            SDL_Vertex vert[4];
            for(int i = 0; i < 4; i++)
            {
                vert[i].position.x = q.vert_coords[2*i];
                vert[i].position.y = q.vert_coords[2*i + 1];
                vert[i].color.r = (0.0f + q.c.r)/255;
                vert[i].color.g = (0.0f + q.c.g)/255;
                vert[i].color.b = (0.0f + q.c.b)/255;
                vert[i].color.a = (0.0f + q.c.a)/255;
            }

            int indxs[6];
            for(int i = 0; i < 6; i++)
            {
                indxs[i] = q.inds[i];
            }

            SDL_RenderGeometry(renderer, NULL, vert, 4, indxs, 6);
        } 
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        for(struct point p : points)
        {
            SDL_SetRenderDrawColor(renderer,p.r,p.g,p.b,p.a);
            SDL_RenderPoint(renderer,p.x,p.y);
        }
        //render text
        for(struct text t : texts)
        {
            SDL_SetRenderDrawColor(renderer, t.c.r , t.c.g, t.c.b, t.c.a);
            SDL_SetRenderScale(renderer,t.size/10,t.size/10);
            SDL_RenderDebugText(renderer, t.x, t.y, t.words);    
        }
        SDL_SetRenderScale(renderer,scale,scale);
        SDL_RenderPresent(renderer);
    }

    void clear()
    {
        points.clear();
        surfaces.clear();
        texts.clear();
    }

    void input()
    {
        SDL_PollEvent(eptr);
    }

    int getHeight(){return height;}
    int getWidth(){return width;}
};