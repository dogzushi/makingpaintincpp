#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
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


int letters[26][7] = {
    { 14, 17, 17, 31, 17, 17, 17 },
    { 30, 17, 17, 30, 17, 17, 30 },
    { 14, 17, 16, 16, 16, 17, 14 },
    { 30, 17, 17, 17, 17, 17, 30 },
    { 31, 16, 16, 30, 16, 16, 31 },
    { 31, 16, 16, 30, 16, 16, 16 },
    { 14, 17, 16, 23, 17, 17, 14 },
    { 17, 17, 17, 31, 17, 17, 17 },
    { 14,  4,  4,  4,  4,  4, 14 },
    { 7,  2,  2,  2,  2, 18, 12 },
    { 17, 18, 20, 24, 20, 18, 17 },
    { 16, 16, 16, 16, 16, 16, 31 },
    { 17, 27, 21, 21, 17, 17, 17 },
    { 17, 17, 25, 21, 19, 17, 17 },
    { 14, 17, 17, 17, 17, 17, 14 },
    { 30, 17, 17, 30, 16, 16, 16 },
    { 14, 17, 17, 17, 21, 18, 13 },
    { 30, 17, 17, 30, 20, 18, 17 },
    { 15, 16, 16, 14,  1,  1, 30 },
    { 31,  4,  4,  4,  4,  4,  4 },
    { 17, 17, 17, 17, 17, 17, 14 },
    { 17, 17, 17, 17, 17, 10,  4 },
    { 17, 17, 17, 21, 21, 21, 10 },
    { 17, 17, 10,  4, 10, 17, 17 },
    { 17, 17, 10,  4,  4,  4,  4 },
    { 31,  1,  2,  4,  8, 16, 31 },
};

void letter(Picture& img, int letter, int x, int y, int size, int r, int g, int b) {
    int row = 0;
    while (row < 7) {
        int num = letters[letter][row];
        int col = 4;
        while (col >= 0) {
            if (num % 2 == 1) {
                int dy = 0;
                while (dy < size) {
                    int dx = 0;
                    while (dx < size) {
                        onlyBrush(img, x + col * size + dx, y + row * size + dy, r, g, b);
                        dx++;
                    }
                    dy++;
                }
            }
            num = num / 2;
            col--;
        }
        row++;
    }
}

void textfunc(Picture& img, char word[], int count, int x, int y, int size, int r, int g, int b) {
    int i = 0;
    while (i < count) {
        if (word[i] >= 'A' && word[i] <= 'Z') {
            letter(img, word[i] - 'A', x + i * 6 * size, y, size, r, g, b);
        }
        i++;
    }
}

int showText(char word[], int count) {
    cout << "Your text: ";
    int i = 0;
    while (i < count) {
        cout << word[i];
        i++;
    }
    cout << endl;
    return i;
}

void crop(Picture& img, int x1, int x2, int y1, int y2) {
    if (y1 >= img.W || y2 >= img.H) {
        cout << "click inside the picture " << endl;
        return;
    }
    if (y1 < x1 || y2 < x2) {
        cout << "learn how to click the coordinates bozo " << endl;
        return;
    }

    int width = y1 - x1 + 1;
    int height = y2 - x2 + 1;

    int y = 0;
    while (y < height) {
        int x = 0;
        while (x < width) {
            img.pic[y][x][0] = img.pic[x2 + y][x1 + x][0];
            img.pic[y][x][1] = img.pic[x2 + y][x1 + x][1];
            img.pic[y][x][2] = img.pic[x2 + y][x1 + x][2];
            x++;
        }
        y++;
    }
    img.W = width;
    img.H = height;

    cout << "image cropped " << endl;

}

bool loadBMP(Picture& img) {
    unsigned char data_header[54]; //ive completely used lab for bmp including. entriely lab and assignments. 
    int R, C, row_padding, pixel_offset;

    ifstream filein("input.bmp", ios::in | ios::binary);
    if (!filein) {
        cout << "input.bmp could not be opened" << endl;
        return false;
    }

    filein.read((char*)data_header, 54);
    if (filein.gcount() < 54) {
        cout << "header could not be read" << endl;
        return false;
    }
    if (data_header[0] != 'B' || data_header[1] != 'M') {
        cout << "This is not a BMP file" << endl;
        return false;
    }
    if (data_header[28] != 24) {
        cout << "Only 24-bit BMP files are supported" << endl;
        return false;
    }
    C = data_header[18] + data_header[19] * 256 + data_header[20] * 65536 + data_header[21] * 16777216;
    R = data_header[22] + data_header[23] * 256 + data_header[24] * 65536 + data_header[25] * 16777216;
    pixel_offset = data_header[10] + data_header[11] * 256 + data_header[12] * 65536 + data_header[13] * 16777216;
    if (pixel_offset != 54) {
        cout << "Pixel data does not start at byte 54" << endl;
        return false;
    }
    if (R > 1000 || C > 1000) {
        cout << "Image is " << C << " x " << R << ", but the maximum is 1000 x 1000" << endl;
        return false;
    }
    row_padding = 0;
    if ((C * 3) % 4 != 0) {
        row_padding = 4 - ((C * 3) % 4);
    }
    cout << "Rows: " << R << " Cols: " << C << " Padding per row: " << row_padding << " bytes" << endl;

    img.W = C;
    img.H = R;
    int r = 0;
    while (r < R) {
        int y = R - 1 - r;
        filein.read((char*)img.pic[y], 3 * C);
        filein.ignore(row_padding);

        int x = 0;
        while (x < C) {
            unsigned char blue = img.pic[y][x][0];
            img.pic[y][x][0] = img.pic[y][x][2];
            img.pic[y][x][2] = blue;
            x++;
        }
        r++;
    }
    if (!filein) {
        cout << "error reading pixel data" << endl;
        return false;
    }
    filein.close();
    cout << "input.bmp loaded" << endl;
    return true;
}

void shape(Picture& img, int choice, int px[], int py[], int r, int g, int b) {
    if (choice == 1) {
        line(img, px[1], px[2], py[1], py[2], r, g, b);
        cout << "line" << endl;
    }
    else if (choice == 2) {
        rect(img, px[1], py[1], px[2], py[2], r, g, b);
        cout << "rectangle" << endl;
    }
    else if (choice == 3) {
        triangle(img, px[0], py[0], px[1], py[1], px[2], py[2], r, g, b);
        cout << "triangle" << endl;
    }
    else if (choice == 4) {
        circle(img, px[1], py[1], px[2], py[2], r, g, b);
        cout << "circle" << endl;
    }
    else if (choice == 5) {
        arc(img, px[1], py[1], px[2], py[2], r, g, b);
        cout << "arc" << endl;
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

    int rnR = 255;
    int rnG = 0;
    int rnB = 0;


    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    int PointX[3] = { 0,0,0 };
    int PointY[3] = { 0,0,0 };

    int readNum = 0;
    int save = 5;
    int saveOld = 5;

    char text[50];
    bool typing = false;
    int textCount = 0;
    bool menuOpen = false;
       
    while (display(img, 60)) {
        if (typing == false && is_key_pressed(258)) {
            typing = true;
            textCount = 0;
            cout << "Welcome to Typing Airlines. Type and press enter to put it on screen " << endl;
        }

        if (typing == true) {
            char let = 'A';
            while (let <= 'Z') {
                if (is_key_pressed(let) && textCount < 50) {
                    text[textCount] = let;
                    textCount++;
                    showText(text, textCount);
                }
                let++;
            }

        if (is_key_pressed(32)) {
            text[textCount] = ' ';

            textCount++;
            showText(text, textCount);
        }
        if (is_key_pressed(259)) {
            textCount--;
            showText(text, textCount);
        }

        if (is_key_pressed(257)) {
            textfunc(img, text, textCount, PointX[2], PointY[2], save, rnR, rnG, rnB);
            typing = false;
            cout << "Text drawn" << endl;
        }
        continue;
}

        if (menuOpen == false && is_key_pressed('H')) {
            menuOpen = true;
            cout << "shapes: 1 = line, 2 = rectangle, 3 = triangle, 4 = circle, 5 = arc, Esc = close" << endl;
        }
        if (menuOpen == true) {
            char key = '1';
            while (key <= '5') {
                if (is_key_pressed(key)) {
                    shape(img, key - '0', PointX, PointY, rnR, rnG, rnB);
                    menuOpen = false;
                }
                key++;
            }
            if (is_key_pressed(256)) {
                menuOpen = false;
                cout << "menu closed" << endl;
            }
            continue;
        }

        if (is_key_pressed(290)) {
            rnR = 255;
            rnG = 0;
            rnB = 0;
            cout << "Colour: red" << endl;
        }
        if (is_key_pressed(291)) {
            rnR = 0;
            rnG = 255;
            rnB = 0;
            cout << "Colour: green" << endl;
        }
        if (is_key_pressed(292)) {
            rnR = 0;
            rnG = 0;
            rnB = 255;
            cout << "Colour: blue" << endl;
        }

        if (is_key_pressed('Q')) {
            close_display();   
        }

        if (is_key_pressed('G')) {
            grey(img);
            cout << "Well look what you did misterman. ur screen is gray! " << endl;
        };
        
        if (is_key_pressed('R')) {
            red(img);
            cout << "blood bath " << endl;
        }

        if (is_key_pressed('T')) {
            tint(img, 0, 0, 255);
            cout << "did u accidently wear colored sunglasses? " << endl;
        }

        readNum = read_number(readNum);
        if (is_key_pressed(257)) {
            if (readNum > 0) {
                saveOld = save;
                save = readNum;
                cout << "Number set to " << save << endl;
            }
            readNum = 0;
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
            line(img, PointX[1], PointX[2],PointY[1], PointY[2], rnR, rnG, rnB);
            cout << "heres a line, mother of all my shapes  "<< endl; 
        }

        if (is_key_pressed('P')) {
            triangle(img, PointX[0], PointY[0], PointX[1], PointY[1], PointX[2], PointY[2], rnR, rnG, rnB);
            cout << "first child of line" << endl;
        }

        if (is_key_pressed('O')) {
            rect(img, PointX[1], PointY[1], PointX[2], PointY[2], rnR, rnG, rnB);
            cout << "second child of line" << endl;
        }

        if (is_key_pressed('C')) {
            circle(img, PointX[1], PointY[1], PointX[2], PointY[2], rnR, rnG, rnB);
            cout << "circle from platonic heaven " <<endl;
        }

        if (is_key_pressed(256))  { //256 is escape
            resetBoard(img);
            cout << "i dont have to close the board again and again now" << endl;
        }

        if (is_key_pressed('H')) {
            arc(img, PointX[1], PointY[1], PointX[2], PointY[2], rnR, rnG, rnB);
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

        if (is_key_pressed('K')) {
            crop(img, PointX[1], PointY[1], PointX[2], PointY[2]);
        }

        if (is_key_pressed('W')) {
            loadBMP(img);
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
                    onlyBrush(img, px, py,rnR, rnG, rnB);
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


