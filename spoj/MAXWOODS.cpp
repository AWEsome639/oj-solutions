#include <bits/stdc++.h>
using namespace std;
static const int NEG=-1000000000;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int m,n; scanf("%d %d",&m,&n);
        vector<string> g(m);
        for(int i=0;i<m;i++){ char buf[305]; scanf("%s",buf); g[i]=buf; }
        vector<vector<int>> dr(m, vector<int>(n, NEG)), dl(m, vector<int>(n, NEG));
        auto ok=[&](int r,int c){ return r>=0&&r<m&&c>=0&&c<n&&g[r][c]!='#'; };
        auto val=[&](int r,int c){ return g[r][c]=='T'?1:0; };
        for(int r=0;r<m;r++){
            vector<int> enR(n, NEG), enL(n, NEG);
            for(int c=0;c<n;c++){
                if(!ok(r,c)) continue;
                if(r==0 && c==0) enR[c]=0; // start facing right before counting this cell
                if(r>0){
                    if(dl[r-1][c]>NEG/2) enR[c]=max(enR[c], dl[r-1][c]); // move down from facing left -> face right
                    if(dr[r-1][c]>NEG/2) enL[c]=max(enL[c], dr[r-1][c]); // move down from facing right -> face left
                }
            }
            for(int c=0;c<n;c++){
                if(!ok(r,c)) continue;
                int best=enR[c];
                if(c>0 && dr[r][c-1]>NEG/2) best=max(best, dr[r][c-1]);
                if(best>NEG/2) dr[r][c]=best+val(r,c);
            }
            for(int c=n-1;c>=0;c--){
                if(!ok(r,c)) continue;
                int best=enL[c];
                if(c+1<n && dl[r][c+1]>NEG/2) best=max(best, dl[r][c+1]);
                if(best>NEG/2) dl[r][c]=best+val(r,c);
            }
        }
        int ans=0;
        for(int r=0;r<m;r++) for(int c=0;c<n;c++) ans=max(ans, max(dr[r][c], dl[r][c]));
        printf("%d\n", ans);
    }
    return 0;
}
