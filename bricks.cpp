#include "Screen.h"
#include "input.h"
#include <numeric>

//g++ -std=c++20 main.cpp -o bricks -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks
const int dScale = 2;

struct Shape * activeShape;

void drawLine(Screen& screen, float sx, float sy, float ex, float ey, struct color c)
{
    float dx,dy;
    dx = ex-sx;
    dy = ey-sy;
    float length = std::sqrt(dx*dx + dy*dy);
    float angle = std::atan2(dy,dx);
    
    for(int i =0; i < length*dScale; i++){
        screen.drawPixel(sx + std::cos(angle) * i / dScale,
                     sy + std::sin(angle) * i / dScale,
                    c);
    }
}

void makeGrid(Shape& grid, Screen& screen, int gstart, int gend, int ggap)
{
    connection c;
    int pi = 0;
    int vpi = 0;

    face floor;
    floor.color = gray;

    //make guides
    voxel gys,gye;
    gys.y = screen.getHeight()/2;
    gys.x = gstart-5;
    gys.z = gend-gstart +5;
    gys.color = green;
    gye = gys;
    gye.y+= 20;
    grid.v_points.push_back(gys);
    grid.v_points.push_back(gye);
    c = {vpi,vpi+1};
    c.color = green;
    grid.v_conns.push_back(c);
    vpi+=2;

    voxel gxs,gxe;
    gxs.y = screen.getHeight()/2;
    gxs.x = gstart-5;
    gxs.z = gend-gstart +5;
    gxs.color = red;
    gxe = gxs;
    gxe.x+= 20;
    grid.v_points.push_back(gxs);
    grid.v_points.push_back(gxe);
    c = {vpi,vpi+1};
    c.color = red;
    grid.v_conns.push_back(c);
    vpi+=2;

    voxel gzs,gze;
    gzs.y = screen.getHeight()/2;
    gzs.x = gstart-5;
    gzs.z = gend-gstart +5;
    gzs.color = blue;
    gze = gzs;
    gze.z-= 20;
    grid.v_points.push_back(gzs);
    grid.v_points.push_back(gze);
    c = {vpi,vpi+1};
    c.color = blue;
    grid.v_conns.push_back(c);
    vpi+=2;

    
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

        //push corner points to the floor
        if(i == 0){floor.verts.push_back(pi);}
        else if(i == gend - gstart){floor.verts.push_back(pi+1);}
        //make connections between edgepoints
        c = {pi,pi+1};
        grid.conns.push_back(c);
        pi+=2;
        //add markers above edge points
        voxel mark;
        for(int i = 1; i < 3; i++)
        {
            mark = near;
            mark.y+=i;
            grid.v_points.push_back(mark);
            vpi++;
            mark = far;
            mark.y+=i;
            grid.v_points.push_back(mark);
            vpi++;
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

        //push corner points to floor
        if(i == 0){floor.verts.push_back(pi+1);}
        else if(i == gend - gstart){floor.verts.push_back(pi);}

        c = {pi,pi+1};
        c.color = grid.lColor;
        grid.conns.push_back(c);
        pi+=2;
        //add extra markers above
        for(int i = 1; i < 3; i++)
        {
            mark = left;
            mark.y+=i;
            grid.v_points.push_back(mark);
            vpi++;
            mark = right;
            mark.y+=i;
            grid.v_points.push_back(mark);
            vpi++;
        }
    }
    grid.centroid = calcCentroid(grid.points);
    grid.faces.push_back(floor);
}

void getTriOrder(face f, int n, int v[])
{
    //this method will only work for polygonal faces
    for(int i = 0; i < n; i+=3)
    {
        v[i] = 0;
        v[i+1] = (i/3)+1;
        v[i+2] = (i/3)+2;
    }
}

void fillFaces(Shape& shape, Screen& screen)
{
    int ni = 0;

    for(face& f : shape.faces)
    {
        float vects[8];
        int i = 0;
        for(int v : f.verts)
        {
            vects[i] = (shape.points[v].x);
            vects[i+1] = (shape.points[v].y);
            i+=2;
        }
        ni = (f.verts.size()-2) * 3;
        int inds[ni];
        getTriOrder(f, ni, inds);
        screen.drawFace(vects, f.verts.size(), inds, ni, &(f.color));
    }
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
    char * title = (char *) "bricks";
    int len = 6;
    while(true)
    {
        //draw grid
        activeShape = &grid;
        for(connection& c : activeShape->v_conns)
        {
            drawLine(screen, 
                activeShape->v_points[c.a].x,activeShape->v_points[c.a].y,
                activeShape->v_points[c.b].x,activeShape->v_points[c.b].y,
                (c.color.a != 0 ? c.color : activeShape->lColor));//use color of connection if specified, otherwise use shape's lColor
        }
        for(voxel& p : activeShape->v_points)
        {
            screen.drawPixel(p.x,p.y,p.color);
        }
        for(connection& c : activeShape->conns)
        {
            drawLine(screen, 
                activeShape->points[c.a].x,activeShape->points[c.a].y,
                activeShape->points[c.b].x,activeShape->points[c.b].y,
                (c.color.a != 0 ? c.color : activeShape->lColor));//use color of connection if specified, otherwise use shape's lColor
        }
        for(voxel& p : activeShape->points)
        {
            screen.drawPixel(p.x,p.y,p.color);
        }
        fillFaces(grid,screen);
        screen.drawText(title,len,screen.getWidth()/2,screen.getHeight() - 10,20,{255,255,255,255});
        screen.show();
        screen.clear();
        screen.input();
        handle_input(screen.eptr, activeShape);
        SDL_Delay(15);
    }
    return 0;
}