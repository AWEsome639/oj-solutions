#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int main(){
    int m,n;
    if(scanf("%d %d",&m,&n)!=2)return 0;
    vector<vector<int>> a(m+1, vector<int>(n+1,0));
    int maxh=0;
    for(int i=1;i<=m;i++)for(int j=1;j<=n;j++){ if(scanf("%d",&a[i][j])!=1) return 0; maxh=max(maxh,a[i][j]); }
    // 方块形状（以左下角为原点，行向上为正，列向右为正）
    // 6 行 x 7 列，空格表示不画
    // 每行：起始列、结束列、内容
    const char* shape[6]={
        "  +---+",
        " /   /|",
        "+---+ |",
        "|   | +",
        "|   |/ ",
        "+---+  "
    };
    const int lo[6]={2,1,0,0,0,0}, hi[6]={6,6,6,6,5,4};
    // shape[r][c] 对应 行' = 5-r，列' = c
    int maxRowUp=0, maxCol=0;
    for(int i=1;i<=m;i++)for(int j=1;j<=n;j++){
        int base=(m-i)*2 + (j-1)*4;
        int top=(m-i)*2 + 3*(a[i][j]-1) + 5;
        maxRowUp=max(maxRowUp, top);
        maxCol=max(maxCol, base+6);
    }
    int R=maxRowUp+1, C=maxCol+1;
    vector<string> g(R, string(C,'.'));
    // 从后往前画
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            for(int k=0;k<a[i][j];k++){
                int col0=(m-i)*2 + (j-1)*4;
                int up0=(m-i)*2 + 3*k;
                for(int r=0;r<6;r++){
                    for(int c=lo[r];c<=hi[r];c++){
                        char ch=shape[r][c];
                        int up=up0 + (5-r);
                        int col=col0 + c;
                        if(up<0||up>=R||col<0||col>=C) continue;
                        g[R-1-up][col]=ch;
                    }
                }
            }
        }
    }
    for(int r=0;r<R;r++) printf("%s\n", g[r].c_str());
    return 0;
}
