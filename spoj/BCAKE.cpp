#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int H,W,K; scanf("%d %d %d",&H,&W,&K);
        int ps[33][33]; memset(ps,0,sizeof(ps));
        char line[64];
        for(int r=1;r<=H;r++){
            scanf("%s",line);
            for(int c=1;c<=W;c++){
                ps[r][c]=ps[r-1][c]+ps[r][c-1]-ps[r-1][c-1]+(line[c-1]=='C'?1:0);
            }
        }
        int best=-1;
        for(int r1=1;r1<=H;r1++) for(int r2=r1;r2<=H;r2++)
        for(int c1=1;c1<=W;c1++) for(int c2=c1;c2<=W;c2++){
            int cnt=ps[r2][c2]-ps[r1-1][c2]-ps[r2][c1-1]+ps[r1-1][c1-1];
            if(cnt==K){ int area=(r2-r1+1)*(c2-c1+1); if(best<0||area<best) best=area; }
        }
        printf("%d\n", best);
    }
    return 0;
}
