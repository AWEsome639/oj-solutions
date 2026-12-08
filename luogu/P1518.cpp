// Luogu P1518 The Tamworth Two (USACO 2.4)
// Farmer John and the cows move one step per minute in the same way:
// step forward if the next cell is free, otherwise turn clockwise 90
// degrees in that minute. Output the minute they meet, or 0 if never.
// A repeated full state means they never meet.
#include <cstdio>
using namespace std;
char g[12][12];
bool vis[10][10][4][10][10][4];
int main() {
    for (int i = 0; i < 10; i++) {
        if (scanf("%s", g[i]) != 1) return 0;
    }
    int fx = 0, fy = 0, cx = 0, cy = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (g[i][j] == 'F') { fx = i; fy = j; }
            if (g[i][j] == 'C') { cx = i; cy = j; }
        }
    }
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};
    int fd = 0, cd = 0, t = 0;
    while (true) {
        if (vis[fx][fy][fd][cx][cy][cd]) {
            printf("0\n");
            return 0;
        }
        vis[fx][fy][fd][cx][cy][cd] = true;
        int nfx = fx + dx[fd], nfy = fy + dy[fd];
        if (nfx < 0 || nfx >= 10 || nfy < 0 || nfy >= 10 || g[nfx][nfy] == '*') {
            nfx = fx;
            nfy = fy;
            fd = (fd + 1) % 4;
        }
        int ncx = cx + dx[cd], ncy = cy + dy[cd];
        if (ncx < 0 || ncx >= 10 || ncy < 0 || ncy >= 10 || g[ncx][ncy] == '*') {
            ncx = cx;
            ncy = cy;
            cd = (cd + 1) % 4;
        }
        fx = nfx; fy = nfy;
        cx = ncx; cy = ncy;
        t++;
        if (fx == cx && fy == cy) {
            printf("%d\n", t);
            return 0;
        }
    }
}
