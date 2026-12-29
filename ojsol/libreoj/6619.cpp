// LOJ 6619 鸭棋 / duckchess —— 规则模拟
#include <bits/stdc++.h>
using namespace std;

const int R = 10, C = 9;
// color: 0 empty, 1 red, 2 blue
// type: -1 empty, 0 captain,1 guard,2 elephant,3 horse,4 car,5 duck,6 soldier
struct Piece { int color; int type; };

Piece bd[R][C];

const char* TNAME[7] = {"captain","guard","elephant","horse","car","duck","soldier"};
const char* CNAME[3] = {"","red","blue"};

bool inBoard(int x, int y) { return x>=0 && x<R && y>=0 && y<C; }
bool emptyCell(int x, int y) { return inBoard(x,y) && bd[x][y].color==0; }

// rule reachability from (x,y) to (tx,ty), blockers considered; dst occupancy not checked here
bool ruleReach(int x, int y, int tx, int ty) {
    if (!inBoard(x,y) || !inBoard(tx,ty)) return false;
    int dx = tx-x, dy = ty-y;
    if (dx==0 && dy==0) return false;
    int t = bd[x][y].type;
    if (t==0) { // captain
        return abs(dx)+abs(dy)==1;
    } else if (t==1) { // guard
        return abs(dx)==1 && abs(dy)==1;
    } else if (t==6) { // soldier
        return abs(dx)<=1 && abs(dy)<=1;
    } else if (t==2) { // elephant
        if (!(abs(dx)==2 && abs(dy)==2)) return false;
        return emptyCell(x+dx/2, y+dy/2);
    } else if (t==3) { // horse
        if (abs(dx)==2 && abs(dy)==1) return emptyCell(x+dx/2, y);
        if (abs(dx)==1 && abs(dy)==2) return emptyCell(x, y+dy/2);
        return false;
    } else if (t==4) { // car
        if (dx!=0 && dy!=0) return false;
        if (dx==0) {
            int l=min(y,ty), rr=max(y,ty);
            for (int k=l+1;k<rr;k++) if (bd[x][k].color) return false;
        } else {
            int l=min(x,tx), rr=max(x,tx);
            for (int k=l+1;k<rr;k++) if (bd[k][y].color) return false;
        }
        return true;
    } else { // duck t==5
        if (abs(dx)==3 && abs(dy)==2) {
            int sx=dx/3, sy=dy/2;
            return emptyCell(x+2*sx, y+sy) && emptyCell(x+sx, y);
        }
        if (abs(dx)==2 && abs(dy)==3) {
            int sx=dx/2, sy=dy/3;
            return emptyCell(x+sx, y+2*sy) && emptyCell(x, y+sy);
        }
        return false;
    }
}

bool findCaptain(int c, int &cx, int &cy) {
    for (int i=0;i<R;i++) for (int j=0;j<C;j++)
        if (bd[i][j].color==c && bd[i][j].type==0) { cx=i; cy=j; return true; }
    return false;
}

// can color c legally capture the other captain in one move?
bool attackExists(int c) {
    int ex, ey;
    int other = (c==1?2:1);
    if (!findCaptain(other, ex, ey)) return false;
    for (int i=0;i<R;i++) for (int j=0;j<C;j++) {
        if (bd[i][j].color != c) continue;
        if (ruleReach(i,j,ex,ey)) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i=0;i<R;i++) for (int j=0;j<C;j++) bd[i][j]={0,-1};

    int order[9] = {4,3,2,1,0,1,2,3,4}; // car,horse,elephant,guard,captain,...
    for (int j=0;j<9;j++) {
        bd[0][j] = {1, order[j]};
        bd[9][j] = {2, order[j]};
    }
    bd[2][0]={1,5}; bd[2][8]={1,5};
    bd[7][0]={2,5}; bd[7][8]={2,5};
    for (int j=0;j<9;j+=2) {
        bd[3][j]={1,6};
        bd[6][j]={2,6};
    }

    int Q; cin>>Q;
    int turn = 1;
    bool over = false;
    while (Q--) {
        int xs,ys,xt,yt; cin>>xs>>ys>>xt>>yt;
        if (over) { cout<<"Invalid command\n"; continue; }
        Piece src = bd[xs][ys];
        if (src.color != turn) { cout<<"Invalid command\n"; continue; }
        if (!inBoard(xt,yt)) { cout<<"Invalid command\n"; continue; }
        Piece dst = bd[xt][yt];
        if (dst.color == src.color) { cout<<"Invalid command\n"; continue; }
        if (!ruleReach(xs,ys,xt,yt)) { cout<<"Invalid command\n"; continue; }

        Piece captured = dst;
        bd[xt][yt] = src;
        bd[xs][ys] = {0,-1};

        bool ended = (captured.color!=0 && captured.type==0);
        bool chk = false;
        if (!ended) chk = attackExists(1) || attackExists(2);
        if (ended) over = true;

        cout << CNAME[src.color] << " " << TNAME[src.type] << ";";
        if (captured.color==0) cout << "NA;";
        else cout << CNAME[captured.color] << " " << TNAME[captured.type] << ";";
        cout << (chk?"yes":"no") << ";" << (ended?"yes":"no") << "\n";

        if (!ended) turn = (turn==1?2:1);
    }
    return 0;
}
