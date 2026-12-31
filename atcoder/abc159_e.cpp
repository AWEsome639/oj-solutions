#include <bits/stdc++.h>
using namespace std;
int H,W,K;
char S[12][1010];
int main(){
    scanf("%d %d %d",&H,&W,&K);
    for(int i=0;i<H;i++) scanf("%s",S[i]);
    int best=1000000;
    for(int mask=0; mask<(1<<(H-1)); mask++){
        int cuts=__builtin_popcount(mask);
        vector<int> grp(H); int gid=0;
        for(int i=0;i<H;i++){ grp[i]=gid; if(i<H-1 && (mask>>i&1)) gid++; }
        int G=gid+1;
        vector<int> cnt(G,0);
        bool ok=true; int vcuts=0;
        for(int j=0;j<W && ok;j++){
            vector<int> add(G,0);
            for(int i=0;i<H;i++) add[grp[i]] += (S[i][j]=='1');
            bool over=false;
            for(int t=0;t<G;t++) if(cnt[t]+add[t]>K) over=true;
            if(over){
                vcuts++;
                bool bad=false;
                for(int t=0;t<G;t++){ if(add[t]>K) bad=true; cnt[t]=add[t]; }
                if(bad) ok=false;
            } else { for(int t=0;t<G;t++) cnt[t]+=add[t]; }
        }
        if(ok) best=min(best, cuts+vcuts);
    }
    printf("%d\n",best);
    return 0;
}
