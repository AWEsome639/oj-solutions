#include <bits/stdc++.h>
using namespace std;
const long long NEG=-1;
long long f[3][5005];
vector<pair<long long,long long>> items[3];
int main(){
    int N,X; scanf("%d %d",&N,&X);
    for(int i=0;i<N;i++){
        int v; long long a,c; scanf("%d %lld %lld",&v,&a,&c);
        items[v-1].push_back({c,a});
    }
    for(int t=0;t<3;t++){
        for(int c=0;c<=X;c++) f[t][c]=NEG;
        f[t][0]=0;
        for(auto &it: items[t]){
            long long cost=it.first, val=it.second;
            for(int c=X;c>=cost;c--) if(f[t][c-cost]!=NEG){
                long long cand=f[t][c-cost]+val;
                if(cand>f[t][c]) f[t][c]=cand;
            }
        }
    }
    vector<long long> best12(X+1,0);
    for(int c=0;c<=X;c++){
        long long b=0;
        for(int c1=0;c1<=c;c1++){
            if(f[0][c1]==NEG||f[1][c-c1]==NEG) continue;
            long long m=min(f[0][c1],f[1][c-c1]);
            if(m>b) b=m;
        }
        best12[c]= (c)?max(best12[c-1],b):b;
    }
    long long ans=0;
    for(int c3=0;c3<=X;c3++){
        if(f[2][c3]==NEG) continue;
        long long m=min(f[2][c3],best12[X-c3]);
        if(m>ans) ans=m;
    }
    printf("%lld\n",ans);
    return 0;
}
