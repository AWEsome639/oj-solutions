#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int N,P; scanf("%d %d",&N,&P);
        vector<int> col(P,0), row(N,0);
        for(int i=0;i<N;i++){
            for(int j=0;j<P;j++){
                int x; scanf("%d",&x);
                if(x){ row[i]++; col[j]++; }
            }
        }
        bool c1=true, c2=true, c3=true;
        for(int j=0;j<P;j++) if(col[j]==0) c1=false;
        for(int i=0;i<N;i++) if(row[i]<1) c2=false;
        for(int i=0;i<N;i++) if(row[i]>=P) c3=false;
        int score=(c1?4:0)+(c2?2:0)+(c3?1:0);
        printf("Case %d: %d\n", tc, score);
    }
    return 0;
}
