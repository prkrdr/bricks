#include "Screen.h"
#include <numeric>

//g++ -std=c++20 main.cpp -o bricks -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks
const int dScale = 2;

struct vec3
{
    float x,y,z;
};
struct connection
{
    int a,b;
};

void rotate(vec3& point, float x = 1, float y = 1, float z = 1)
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

vec3 calcCentroid(std::vector<vec3> points)
{
    vec3 c = {0,0,0};
    for(vec3 p : points)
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

void line(Screen& screen, float sx, float sy, float ex, float ey)
{
    float dx,dy;
    dx = ex-sx;
    dy = ey-sy;
    float length = std::sqrt(dx*dx + dy*dy);
    float angle = std::atan2(dy,dx);
    
    for(int i =0; i < length*dScale; i++){
        screen.pixel(sx + std::cos(angle) * i / dScale,
                     sy + std::sin(angle) * i / dScale);
    }
}

int main()
{
    Screen screen;
    std::vector<vec3> points ={
        //front face points
        {100,100,100},//0
        {200,100,100},//1
        {200,200,100},//2
        {100,200,100},//3
        //back face points
        {100,100,200},//4
        {200,100,200},//5
        {200,200,200},//6
        {100,200,200}};//7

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
        for(vec3& p : points)
        {
            p.x -= c.x;
            p.y -= c.y;
            p.z -= c.z;
            rotate(p,0.02, 0.001, 0.004);
            p.x += c.x;
            p.y += c.y;
            p.z += c.z;
            screen.pixel(p.x,p.y);
        }
        //draw lines between connected points
        for(connection& conn : connections)
        {
            line(screen, points[conn.a].x,points[conn.a].y,
                        points[conn.b].x,points[conn.b].y);
        }
        screen.show();
        screen.clear();
        screen.input();
        SDL_Delay(30);
    }
    return 0;
}