#include <bits/stdc++.h>


using namespace std;

char cube[6][2][2];

void initCube() {
    char colors[] = {'W', 'Y', 'O', 'R', 'G', 'B'};
    for (int f = 0; f< 6;f++){
        for (int r = 0; r < 2; r++) {
            for (int c = 0; c < 2; c++) {
                cube[f][r][c] = colors[f];
            }
        }
    }
}

void rotF(int f, bool cw) {
    char t[2][2];
    for(int r=0; r<2; r++) for(int c=0; c<2; c++) t[r][c] = cube[f][r][c];
    if (cw) {
        cube[f][0][0] = t[1][0]; cube[f][0][1] = t[0][0];
        cube[f][1][0] = t[1][1]; cube[f][1][1] = t[0][1];
    } else {
        cube[f][0][0] = t[0][1]; cube[f][0][1] = t[1][1];
        cube[f][1][0] = t[0][0]; cube[f][1][1] = t[1][0];
    }
}

void moveU() {
    rotF(0, true);
    char t0 = cube[4][0][0], t1 = cube[4][0][1];
    cube[4][0][0] = cube[3][0][0]; cube[4][0][1] = cube[3][0][1];
    cube[3][0][0] = cube[5][0][0]; cube[3][0][1] = cube[5][0][1];
    cube[5][0][0] = cube[2][0][0]; cube[5][0][1] = cube[2][0][1];
    cube[2][0][0] = t0; cube[2][0][1] = t1;
}

void moveR() {
    rotF(3, true);
    char t0 = cube[4][0][1], t1 = cube[4][1][1];
    cube[4][0][1] = cube[1][0][1]; cube[4][1][1] = cube[1][1][1];
    cube[1][0][1] = cube[5][1][0]; cube[1][1][1] = cube[5][0][0];
    cube[5][1][0] = cube[0][0][1]; cube[5][0][0] = cube[0][1][1];
    cube[0][0][1] = t0; cube[0][1][1] = t1;
}

void rotateCubeRight() {
    char t[2][2];
    for(int r=0; r<2; r++) for(int c=0; c<2; c++) t[r][c] = cube[4][r][c];
    for(int r=0; r<2; r++) for(int c=0; c<2; c++) {
        cube[4][r][c] = cube[3][r][c];
        cube[3][r][c] = cube[5][r][c];
        cube[5][r][c] = cube[2][r][c];
        cube[2][r][c] = t[r][c];
    }
    rotF(0, false); rotF(1, true);
}

void rotateCubeDown() {
    char t[2][2];
    for(int r=0; r<2; r++) for(int c=0; c<2; c++) t[r][c] = cube[0][r][c];
    for(int r=0; r<2; r++) for(int c=0; c<2; c++) {
        cube[0][r][c] = cube[4][r][c];
        cube[4][r][c] = cube[1][r][c];
        cube[1][r][c] = cube[5][1-r][1-c];
        cube[5][r][c] = t[1-r][1-c];
    }
    rotF(3, true); rotF(2, false);
}

void print() {
    string n[] = {"Up", "Down", "Left", "Right", "Front", "Back"};
    for (int f = 0; f < 6; f++) {
        cout << n[f] << ": " << cube[f][0][0] << cube[f][0][1] << "|" << cube[f][1][0] << cube[f][1][1] << "  ";
        if(f % 2 != 0) cout << endl;
    }

}

int main() {
    initCube();
    vector<string> moves = {"u", "r", "D", "R"};
    print();
    for (string m:moves) {
        cout << "Action: " << m << endl;
        if (m == "u") moveU();
        else if (m == "r") moveR();
        else if (m == "D") rotateCubeDown();
        else if (m == "R") rotateCubeRight();
        print();
    }
    return 0;
}
