#include "Screen.h"
#include "input.h"
#include <numeric>

//g++ -std=c++20 main.cpp -o bricks -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks
const int dScale = 2;

struct Shape * activeShape;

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

void makeGrid(Shape& grid, Screen& screen, int gstart, int gend, int ggap)
{
    connection c;
    int pi = 0;

    //make guides
    voxel gs,ge;
    gs.y = screen.getHeight()/2;
    gs.x = gstart;
    gs.z = gend-gstart;
    gs.color = green;
    ge = gs;
    ge.y+= 20;
    grid.points.push_back(gs);
    grid.points.push_back(ge);
    c = {pi,pi+1};
    c.color = green;
    grid.conns.push_back(c);
    pi+=2;

    for(int i = 0; i <= gend-gstart; i+=ggap)
    {
        //make near and far edge points
        voxel near,far,left,right;

        near.color = yellow;
        far.color = green;
        near.z = 0;
        far.z = gend-gstart;
        near.x = i + gstart;
        far.x = i + gstart;
        near.y = screen.getHeight()/2;
        far.y = screen.getHeight()/2;
        grid.points.push_back(near);
        grid.points.push_back(far);
        //make connections between edgepoints
        c = {pi,pi+1};
        grid.conns.push_back(c);
        pi+=2;
        //add markers above edge points
        voxel mark;
        for(int i = 1; i < 4; i++)
        {
            mark = near;
            mark.y+=i;
            grid.points.push_back(mark);
            pi++;
            mark = far;
            mark.y+=i;
            grid.points.push_back(mark);
            pi++;
        }

        //make left and right end points
        left.color = blue;
        right.color = red;
        left.z = i;
        right.z = i;
        left.x = gstart;
        right.x = gend;
        left.y = screen.getHeight()/2;
        right.y = screen.getHeight()/2;
        grid.points.push_back(left);
        grid.points.push_back(right);
        //make connections between
        c = {pi,pi+1};
        c.color = grid.lColor;
        grid.conns.push_back(c);
        pi+=2;
        //add extra markers above
        for(int i = 1; i < 4; i++)
        {
            mark = left;
            mark.y+=i;
            grid.points.push_back(mark);
            pi++;
            mark = right;
            mark.y+=i;
            grid.points.push_back(mark);
            pi++;
        }
    }
    grid.centroid = calcCentroid(grid.points);
}

int main()
{
    Screen screen;
    //make edges of grid
    Shape grid;
    makeGrid(grid,screen,
        screen.getWidth()/2 - 100, 
    screen.getWidth()/2 + 100,10);
    //rotate grid for startup
    rotateShape(grid,0,-135*deg,0);
    rotateShape(grid,30*deg,0,0);
    while(true)
    {
        //draw grid
        activeShape = &grid;
        for(connection& c : grid.conns)
        {
            line(screen, 
                activeShape->points[c.a].x,activeShape->points[c.a].y,
                activeShape->points[c.b].x,activeShape->points[c.b].y,
                (c.color.a != 0 ? c.color : activeShape->lColor));//use color of connection if specified, otherwise use shape's lColor
        }
        for(voxel& p : grid.points)
        {
            screen.pixel(p.x,p.y,p.color);
        }
        screen.show();
        screen.clear();
        screen.input();
        handle_input(screen.eptr, activeShape);
        SDL_Delay(15);
    }
    return 0;
}