#include <iostream>
#include <conio.h>
#include <ctime>

struct vf{
    float x, y;
};

int X = 120;
int Y = 30;
int y = Y / 2;
vf s{X/2, Y/2};
vf v{0.002f, 0.002f};
char* grid = new char[Y * X];

void clear(){
    for(int i = 0; i < X * Y; i++){
        grid[i] = ' ';
    }
}

void desk(){
    for(int i = -2; i < 4; i++){
        grid[X * (y - i) + 3] = '|';
    }
    for(int i = 0; i < X; i++){
        grid[i] = '-';
        grid[(Y - 1) * X + i] = '-';
    }
    for(int i = 0; i < Y; i++){
        grid[i * X - 1] = '|';
    }
    grid[X - 1] = ' ';
    grid[X * Y - 1] = ' ';
}

void ball(){
    grid[X*int(s.y) + int(s.x)] = '@';
}

void run(){
    srand(time(0));
    v.x = (rand() % 10 - 5) * 0.0003f;
    v.y = (rand() % 10 - 5) * 0.0003f;
    for(int i = 0; true; i++){
        clear();
        if (_kbhit()) {
            int ch = _getch();
            if(ch == 'w' && y > 4) {
                y-=3;
            }
            if(ch == 's' && y < 26){
                y+=3;
            }
        }
        desk();
        if(grid[X*int(s.y + v.y) + int(s.x + v.x)] == '-'){
            v.y*=-1;
        }
        if(grid[X*(1 + int(s.y + v.y)) + int(s.x + v.x)] == '|'){
            v.x*=-1;
        }
        s.x += v.x;
        s.y += v.y;
        ball();
        if(s.x <= 1){
            v.x = (rand() % 10 - 5) * 0.0003f;
            v.y = (rand() % 10 - 5) * 0.0003f;
            s.x = X / 2;
            s.y = Y / 2;
        }
        std::cout << grid;
    }
}

int main(){
    run();
    return 0;
}