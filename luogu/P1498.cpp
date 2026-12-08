// P1498 南蛮图腾：递归分形。n 级图腾高 2^n、宽 2^(n+1)：
// 顶部 1 个 (n-1) 级图腾（横向偏移 h=2^(n-1)），下方左右各 1 个（偏移 0 和 2h）。
// 基元 n=1 画出 "/\" 与 "/__\"，最后每行去掉行尾空格输出。
#include <cstdio>
#include <vector>
#include <string>
using namespace std;
static vector<string> g;
static int H,W;
static inline void put(int x,int y,char c){
    if(x>=0&&x<H&&y>=0&&y<W) g[x][y]=c;
}
static void draw(int n,int x,int y){
    if(n==1){
        put(x,   y+1, '/');
        put(x,   y+2, '\\');
        put(x+1, y,   '/');
        put(x+1, y+1, '_');
        put(x+1, y+2, '_');
        put(x+1, y+3, '\\');
        return;
    }
    int h=1<<(n-1), w=1<<n;
    draw(n-1, x,     y+h);   // 顶部
    draw(n-1, x+h,   y);     // 左下
    draw(n-1, x+h,   y+w);   // 右下
}
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    H=1<<n; W=1<<(n+1);
    g.assign(H, string(W,' '));
    draw(n,0,0);
    for(int i=0;i<H;i++){
        int last=-1;
        for(int j=W-1;j>=0;j--) if(g[i][j]!=' '){ last=j; break; }
        if(last<0) printf("\n");
        else printf("%s\n", g[i].substr(0,last+1).c_str());
    }
    return 0;
}
