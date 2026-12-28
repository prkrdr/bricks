#include "Screen.h"

//g++ main.cpp -o bricks -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks


int main()
{
    Screen screen;

    for(int i = 100; i > 0; i--)
    {
        screen.pixel(rand()%width,rand()%height);
    }
    while(true)
    {
        screen.show();
        screen.input();
    }
}