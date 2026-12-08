#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    const int C=102;
    vector<vector<int>> at(C, vector<int>(C,0));
    for(int i=0;i<n;i++){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;
        at[x][y]=1;
    }
    int best = n?1:0;
    for(int x1=1;x1<C;x1++){
        for(int x2=x1+1;x2<C;x2++){
            // rows[y]: x in [x1,x2] 且 y 相同的点数
            vector<int> rows(C,0), inner(C,0);
            for(int y=1;y<C;y++){
                int c=0;
                for(int x=x1;x<=x2;x++) c+=at[x][y];
                rows[y]=c;
                inner[y]=at[x1][y]+at[x2][y];
            }
            // 前缀（用于开区间求和）
            vector<int> pre(C,0);
            for(int y=1;y<C;y++) pre[y]=pre[y-1]+inner[y];
            for(int y1=1;y1<C;y1++){
                if(rows[y1]==0) continue;
                for(int y2=y1+1;y2<C;y2++){
                    if(rows[y2]==0) continue;
                    int mid = (y2-1>=y1+1)? (pre[y2-1]-pre[y1]) : 0;
                    int tot = rows[y1]+rows[y2]+mid;
                    if(tot>best) best=tot;
                }
            }
        }
    }
    printf("%d\n", best);
    return 0;
}
