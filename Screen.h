#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <algorithm>
#include <iterator>
#include <iostream>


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
struct quad
    {
        float ax,ay,bx,by,cx,cy,dx,dy; 
        int i1,i2,i3,i4,i5,i6;
        int nv,ni;
        color c;
    };

class Screen{
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event e;
    std::vector<struct point> points;
    std::vector<struct quad> surfaces;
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
        p.r = c.r;
        p.g = c.g;
        p.b = c.b;
        p.a = c.a;
        points.push_back(p);
    }

    //draw a face between provided points
    //inds is a list of verticies of the triangles that make up the face
    void drawFace(std::vector<float> verts, int nv, int * inds, int ni, color * col)
    {
        printf("drawing faces...\n");
        quad q;
        q.ax = verts[0];
        q.ay = this->getHeight() -verts[1];
        q.bx = verts[2];
        q.by = this->getHeight() -verts[3];
        q.cx = verts[4];
        q.cy = this->getHeight() -verts[5];
        q.dx = verts[6];
        q.dy = this->getHeight() -verts[7];
        
        q.i1 = inds[0];
        q.i2 = inds[1];
        q.i3 = inds[2];
        q.i4 = inds[3];
        q.i5 = inds[4];
        q.i6 = inds[5];

        q.nv = nv;
        q.ni = ni;

        q.c = *col;

        surfaces.push_back(q);
    }
    
    void show()
    {
        SDL_SetRenderDrawColor(renderer,60,60,60,255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        for(struct point p : points)
        {
            SDL_SetRenderDrawColor(renderer,p.r,p.g,p.b,p.a);
            SDL_RenderPoint(renderer,p.x,p.y);
        }
        for(struct quad q: surfaces)
        {
            /*
            SDL_Vertex verts[q.nv];
            verts[0].position.x = q.ax;
            verts[1].position.x = q.bx;
            verts[2].position.x = q.cx;
            verts[3].position.x = q.dx;
            verts[0].position.y = q.ay;
            verts[1].position.y = q.by;
            verts[2].position.y = q.cy;
            verts[3].position.y = q.dy;
            verts[0].color.r = 255/q.c.r;
            verts[1].color.r = 255/q.c.r;
            verts[2].color.r = 255/q.c.r;
            verts[3].color.r = 255/q.c.r;
            verts[0].color.g = 255/q.c.g;
            verts[1].color.g = 255/q.c.g;
            verts[2].color.g = 255/q.c.g;
            verts[3].color.g = 255/q.c.g;
            verts[0].color.b = 255/q.c.b;
            verts[1].color.b = 255/q.c.b;
            verts[2].color.b = 255/q.c.b;
            verts[3].color.b = 255/q.c.b;
            verts[0].color.a = 255/q.c.a;
            verts[1].color.a = 255/q.c.a;
            verts[2].color.a = 255/q.c.a;
            verts[3].color.a = 255/q.c.a;
            int inds[q.ni];
            inds[0] = q.i1;
            inds[1] = q.i2;
            inds[2] = q.i3;
            inds[3] = q.i4;
            inds[4] = q.i5;
            inds[5] = q.i6;
            
            printf("rendering...\n");
            for(int i = 0; i < 4; i++)
            {
                printf("{%f, %f}\n",verts[i].position.x,verts[i].position.y);
            }
            for(int i = 0; i < 6; i+=3)
            {
                printf("{%d,%d,%d}\n",inds[i],inds[i+1],inds[i+2]);
            }
            printf("nv: %d\nni: %d\n",q.nv,q.ni);
            */

            #define vertLen 4
            SDL_Vertex vert[vertLen];
            printf("{%f, %f}\n{%f, %f}\n{%f, %f}\n{%f, %f}\n",
                q.ax,q.ay,q.bx,q.by,q.cx,q.cy,q.dx,q.dy);

            // center
            vert[0].position.x = q.ax;
            vert[0].position.y = q.ay;
            vert[0].color.r = 1.0;
            vert[0].color.g = 0.0;
            vert[0].color.b = 0.0;
            vert[0].color.a = 1.0;

            // left
            vert[1].position.x = q.bx;
            vert[1].position.y = q.by;
            vert[1].color.r = 0.0;
            vert[1].color.g = 0.0;
            vert[1].color.b = 1.0;
            vert[1].color.a = 1.0;

            // right
            vert[2].position.x = q.cx;
            vert[2].position.y = q.cy;
            vert[2].color.r = 0.0;
            vert[2].color.g = 1.0;
            vert[2].color.b = 0.0;
            vert[2].color.a = 1.0;

            vert[3].position.x = q.dx;
            vert[3].position.y = q.dy;
            vert[3].color.r = 0.0;
            vert[3].color.g = 1.0;
            vert[3].color.b = 0.0;
            vert[3].color.a = 1.0;

            int indxs[6];
            indxs[0] = 0;
            indxs[1] = 1;
            indxs[2] = 2;
            indxs[3] = 0;
            indxs[4] = 2;
            indxs[5] = 3;

            bool r = SDL_RenderGeometry(renderer, NULL, vert, vertLen, indxs, 6);
            if(r){printf("success!\n");}
            else{printf("fail!");}
        } 
        SDL_RenderPresent(renderer);
    }

    void clear()
    {
        points.clear();
        surfaces.clear();
    }

    void input()
    {
        SDL_PollEvent(eptr);
    }

    int getHeight(){return height;}
    int getWidth(){return width;}
};