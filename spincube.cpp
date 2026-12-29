#include "Screen.h"
#include <numeric>

//g++ -std=c++20 main.cpp -o bricks -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks
const int dScale = 2;
const struct color red = {255,0,0,255};
const struct color green = {0,255,0,255};
const struct color blue = {0,0,255,255};
const struct color white = {255,255,255,255};


struct vec3
{
    float x,y,z;
};
struct connection
{
    int a,b;
};
struct voxel
{
    float x,y,z;
    color color = {0,0,0};
};

std::vector<struct voxel> points;

void rotate(voxel& point, float x = 1, float y = 1, float z = 1)
{
    float rad = 0;
    rad = x;
    point.y = std::cos(rad) * point.y - std::sin(rad) * point.z;
    point.z = std::sin(rad) * point.y + std::cos(rad) * point.z;

    rad = y;
    point.x = std::cos(rad) * point.x + std::sin(rad) * point.z;
    point.z = -std::sin(rad) * point.x + std::cos(rad) * point.z;

    rad = z;
    point.x = std::cos(rad) * point.x - std::sin(rad) * point.y;
    point.y = std::sin(rad) * point.x + std::cos(rad) * point.y;
}

vec3 calcCentroid(std::vector<voxel> points)
{
    vec3 c = {0,0,0};
    for(voxel p : points)
    {
        c.x+=p.x;
        c.y+=p.y;
        c.z+=p.z;
    }
    c.x /= points.size();
    c.y /= points.size();
    c.z /= points.size();
    return c;
}

void line(Screen& screen, float sx, float sy, float ex, float ey, struct color c)
{
    float dx,dy;
    dx = ex-sx;
    dy = ey-sy;
    float length = std::sqrt(dx*dx + dy*dy);
    float angle = std::atan2(dy,dx);
    
    for(int i =0; i < length*dScale; i++){
        screen.pixel(sx + std::cos(angle) * i / dScale,
                     sy + std::sin(angle) * i / dScale,
                    c);
    }
}

void handle_input(SDL_Event * e)
    {
        vec3 c = {0,0,0};
        float x,y,z;
        if(e->type == SDL_EVENT_KEY_DOWN)
        {
            switch(e->key.key)
            {
                case SDLK_X: case SDLK_Y: case SDLK_Z:
                    x = (e->key.key == SDLK_X ? 0.01 : 0);
                    y = (e->key.key == SDLK_Y ? 0.01 : 0);
                    z = (e->key.key == SDLK_Z ? 0.01 : 0);
                    c = calcCentroid(points);
                    for(voxel& p : points)
                    {
                        p.x -= c.x;
                        p.y -= c.y;
                        p.z -= c.z;
                        rotate(p,x, y, z);
                        p.x += c.x;
                        p.y += c.y;
                        p.z += c.z;
                    }
                break;
                
                case SDLK_C:
                    for(voxel& p : points)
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

int main()
{
    Screen screen;
    points ={
        //front face points
        {100,100,100,blue},//0
        {200,100,100,blue},//1
        {200,200,100,blue},//2
        {100,200,100,blue},//3
        //back face points
        {100,100,200,blue},//4
        {200,100,200,blue},//5
        {200,200,200,blue},//6
        {100,200,200,blue}};//7

    std::vector<connection> connections
    {
    //side connections
        {0,4},
        {1,5},
        {2,6},
        {3,7},
        
    //front face connections
        {0,1},
        {1,2},
        {2,3},
        {3,0},

    //back face connections
        {4,5},
        {5,6},
        {6,7},
        {7,4}
    };

    vec3 c = calcCentroid(points);
    while(true)
    {
        /*
        for(voxel& p : points)
        {
            p.x -= c.x;
            p.y -= c.y;
            p.z -= c.z;
            rotate(p,0.02, 0.001, 0.004);
            p.x += c.x;
            p.y += c.y;
            p.z += c.z;
        }
            */
        //draw lines between connected points
        for(connection& conn : connections)
        {
            line(screen, points[conn.a].x,points[conn.a].y,
                        points[conn.b].x,points[conn.b].y,red);
        }
        for(voxel& p : points)
        {
            screen.pixel(p.x,p.y,p.color);
            screen.pixel(p.x-1,p.y,p.color);
            screen.pixel(p.x+1,p.y,p.color);
            screen.pixel(p.x,p.y-1,p.color);
            screen.pixel(p.x,p.y+1,p.color);
        }
        screen.show();
        screen.clear();
        screen.input();
        handle_input(screen.eptr);
        SDL_Delay(30);
    }
    return 0;
}