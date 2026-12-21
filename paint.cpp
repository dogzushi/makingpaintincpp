#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;
//bscs26040 - ali raza;


Picture img;

void onlyBrush(Picture& img, int px, int py, int r, int g, int b) {
    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
        img.pic[py][px][0] = r;
        img.pic[py][px][1] = g;
        img.pic[py][px][2] = b;
    }
}

void grey(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int red = img.pic[y][x][0];
            int blue = img.pic[y][x][1];
            int green = img.pic[y][x][2];
            int gray = (red + blue + green) / 3;
            img.pic[y][x][0] = gray;
            img.pic[y][x][1] = gray;
            img.pic[y][x][2] = gray;
            x++;
        }
        y++;
    }
}

void red(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 3;
            img.pic[y][x][2] = 3;
            x++;
        }
        y++;
    };
};

void resetBoard(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] =0;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    };
};

void tint(Picture& img, int r, int g, int b) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = (img.pic[y][x][0] + r) / 2;
            img.pic[y][x][1] = (img.pic[y][x][1] + g) / 2;
            img.pic[y][x][2] = (img.pic[y][x][2] + b) / 2;
            x++;
        }
        y++;
    }
}

void line(Picture& img, int x1, int x2, int y1, int y2, int r, int g, int b) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = dx;
    if (steps < 0) {
        steps = -(steps);
    }

    int stepsY = dy;
    if (stepsY < 0) {
        stepsY = -(stepsY);
    }
  
    if (stepsY> steps) {
        steps = stepsY;
    }
    if (steps == 0) {
        onlyBrush(img, x1, y1, r, g, b);
        return;
    }
    int i = 0;
    while (i <= steps) {
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        onlyBrush(img, x, y ,r, g, b);
        i++;
    }


}

void triangle(Picture& img, int x1, int x2, int y1, int y2, int z1, int z2, int r, int g, int b) {
    line(img, x1, y1, x2, y2, r, g, b);
    line(img, y1, z1, y2, z2, r, g, b);
    line(img, z1, x1, z2, x2, r, g, b);
}

void rect(Picture& img, int x1, int x2, int y1, int y2, int r, int g, int b) {
    line(img, x1, y1, x2, x2, r, g, b);
    line(img, y1, y1, x2, y2, r, g, b);
    line(img, y1, x1, y2, y2, r, g, b);
    line(img, x1, x1, y2, x2, r, g, b);
}

void circle(Picture& img, int x1, int x2, int y1, int y2, int r, int g, int b) {
    int hori = y1 - x1;
    int verti = y2 - x2;

    int pytho = (hori * hori) + (verti * verti);

    int rd = 0;
    int rd01 = (rd + 1) * (rd + 1);
    while (rd01 <= pytho) {
        rd++;
        rd01 = (rd + 1) * (rd + 1);
    }
    if (rd == 0) {
        onlyBrush(img, x1, x2, r, g, b);
        return;
    }

    int out = rd * rd;
    int in = (rd - 3) * (rd - 3);

    int dy = -rd;
    while (dy <= rd) {
        int dx = -rd;
        while (dx <= rd) {
            int distance = (dx * dx) + (dy * dy);
            if (distance <= out && distance > in) {
                onlyBrush(img, x1 + dx, x2 + dy, r, g, b);
            }
            dx++;
        }
        dy++;
    }


}

void arc(Picture& img, int x1, int x2, int y1, int y2, int r, int g, int b) {
    int hori = y1 - x1;
    int verti = y2 - x2;

    int pytho = (hori * hori) + (verti * verti);

    int rd = 0;
    int rd01 = (rd + 1) * (rd + 1);
    while (rd01 <= pytho) {
        rd++;
        rd01 = (rd + 1) * (rd + 1);
    }
    if (rd == 0) {
        onlyBrush(img, x1, x2, r, g, b);
        return;
    }

    int out = rd * rd;
    int in = (rd - 3) * (rd - 3);

    int dy = -rd;
    while (dy <= rd) {
        int dx = -rd;
        while (dx <= rd) {
            int distance = (dx * dx) + (dy * dy);
            int sameSide = (dx * hori) + (dy * verti);
            if (distance <= out && distance > in && sameSide >= 0) {
                onlyBrush(img, x1 + dx, x2 + dy, r, g, b);
            }
            dx++;
        }
        dy++;
    }
}

int read_number(int number) {
    int k = '0';
    while (k <= '9') {
        if (is_key_pressed(k)) {

            if (number < 1000) {
                number = number * 10 + (k - '0');
            }
           
            cout << "Number: " << number << endl;

            if (number > 9999) {
                cout << "nah buddy. cant get u num abv 4 digits. nuh uh " << endl;
            }
        }
        k++;
    }
    if (is_key_pressed(259)) {
        number = number / 10;
        cout << "Number: " << number << endl;
    }
    return number;
}

void border(Picture& img, int thicc, int r, int g, int b) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            if(x < thicc || x >= img.W - thicc || y < thicc || y >= img.H - thicc){
                onlyBrush(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}


void frame(Picture& img, int thicc) {
    int strip = thicc /2;
    border(img, thicc, 255, 255, 255);
    border(img, thicc - strip, 0,0, 255);
}


void mirror(Picture& img){
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W / 2) {
            int mirror = img.W - 1 - x; //0th pixel has a brother at 399 if the pic is 400;
            int redCopy = img.pic[y][x][0];
            int blueCopy = img.pic[y][x][1];
            int greenCopy = img.pic[y][x][2];

            img.pic[y][x][0] = img.pic[y][mirror][0];
            img.pic[y][x][1] = img.pic[y][mirror][1];
            img.pic[y][x][2] = img.pic[y][mirror][2];

            img.pic[y][mirror][0] = redCopy;
            img.pic[y][mirror][1] = blueCopy;
            img.pic[y][mirror][2] = greenCopy;

            x++;
        }
        y++;
    }
}

Picture canvas;

void scale(Picture& img, int size) {
    int width = size;
    int height = size;

    if (width < 1 || height < 1){
        cout << "too small " << endl;
        return;
    };
    if (width > 1000 || height > 1000) {
        cout << "too large " << endl;
        return;
    }

    int y = 0;
    while (y < height) {
        int x = 0;
        while (x < width) {
            int oHeight = y * img.H / height;
            int oWidth = x * img.W / width;
            canvas.pic[y][x][0] = img.pic[oHeight][oWidth][0];
            canvas.pic[y][x][1] = img.pic[oHeight][oWidth][1];
            canvas.pic[y][x][2] = img.pic[oHeight][oWidth][2];
            x++;
        }
        y++;
    }

    img.W = width;
    img.H = height;

   y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = canvas.pic[y][x][0];
            img.pic[y][x][1] = canvas.pic[y][x][1];
            img.pic[y][x][2] = canvas.pic[y][x][2];
            x++;
        }
        y++;
    }
}


void stretch(Picture& img, int size, int size2) {
    int width = size;
    int height = size2;

    if (width < 1 || height < 1) {
        cout << "too small " << endl;
        return;
    };
    if (width > 1000 || height > 1000) {
        cout << "too large " << endl;
        return;
    }

    int y = 0;
    while (y < height) {
        int x = 0;
        while (x < width) {
            int oHeight = y * img.H / height;
            int oWidth = x * img.W / width;
            canvas.pic[y][x][0] = img.pic[oHeight][oWidth][0];
            canvas.pic[y][x][1] = img.pic[oHeight][oWidth][1];
            canvas.pic[y][x][2] = img.pic[oHeight][oWidth][2];
            x++;
        }
        y++;
    }

    img.W = width;
    img.H = height;

    y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = canvas.pic[y][x][0];
            img.pic[y][x][1] = canvas.pic[y][x][1];
            img.pic[y][x][2] = canvas.pic[y][x][2];
            x++;
        }
        y++;
    }
}


int main() {
    img.W = 1000;
    img.H = 1000;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 0;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }


    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    int PointX[3] = { 0,0,0 };
    int PointY[3] = { 0,0,0 };

    int readNum = 0;
    int save = 5;
    int saveOld = 5;

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   
        }

        if (is_key_pressed('G')) {
            grey(img);
            cout << "Well look what you did misterman. ur screen is gray! " << endl;
        };
        

        readNum = read_number(readNum);
        if (is_key_pressed(257)) {
            if (readNum > 0) {
                saveOld = save;
                save = readNum;
                cout << "Number set to " << save << endl;
            }
            readNum = 0;
        }

        if (is_key_pressed('R')) {
            red(img);
            cout << "blood bath " << endl;
        }

        if (is_key_pressed('T')) {
            tint(img, 0, 0, 255);
            cout << "did u accidently wear colored sunglasses? " << endl;
        }

      
        if (is_mouse_right_pressed()) {
            Position pos = get_mouse_pos();
            PointX[0] = PointX[1];
            PointX[1] = PointX[2];
            PointX[2] = pos.x;
            PointY[0] = PointY[1];
            PointY[1] = PointY[2];
            PointY[2] = pos.y;

            cout << "point here: " << pos.x << ", " << pos.y << " " << endl;
        }
     
        if (is_key_pressed('L')) {
            line(img, PointX[1], PointX[2],PointY[1], PointY[2], 255, 255 , 1);
            cout << "heres a line, mother of all my shapes  "<< endl; 
        }

        if (is_key_pressed('P')) {
            triangle(img, PointX[0], PointY[0], PointX[1], PointY[1], PointX[2], PointY[2], 0,0,255);
            cout << "first child of line" << endl;
        }

        if (is_key_pressed('O')) {
            rect(img, PointX[1], PointY[1], PointX[2], PointY[2], 255, 60, 67); 
            cout << "second child of line" << endl;
        }

        if (is_key_pressed('C')) {
            circle(img, PointX[1], PointY[1], PointX[2], PointY[2], 0,0,255);
            cout << "circle from platonic heaven " <<endl;
        }

        if (is_key_pressed(256))  { //256 is escape
            resetBoard(img);
            cout << "i dont have to close the board again and again now" << endl;
        }

        if (is_key_pressed('H')) {
            arc(img, PointX[1], PointY[1], PointX[2], PointY[2], 0, 0, 255);
            cout << "imperfect circle which is half of its parent " << endl;
        }

        if (is_key_pressed('B')) {
            border(img, save, 255, 255, 255);
            cout << "graphics 101 " << endl;
        }

        if (is_key_pressed('F')) {
            frame(img, save );
            cout << "fancier graphics 101 " << endl;
        }

        if (is_key_pressed('M')) {
            mirror(img);
            cout << "the other " << endl;
        }

        if (is_key_pressed('S')) {
            scale(img, save);
            cout << "scaled your image " << endl;
        }

        if ( is_key_pressed('D')){
            stretch(img, save, saveOld);
            cout << "image is stretched " << endl ;
        }

        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }


        
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            
            int dy = -4;
            while (dy <= 4) {
                int dx = -4;
                while (dx <= 4) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    onlyBrush(img, px, py, 0, 240, 2);
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


