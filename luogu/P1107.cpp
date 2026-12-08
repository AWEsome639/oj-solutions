#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static inline int readInt(){
    int c=getchar_unlocked(); while(c<'0'||c>'9') c=getchar_unlocked();
    int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=getchar_unlocked(); }
    return x;
}
int main(){
    int N=readInt(), H=readInt(), D=readInt();
    // cnt[i][h]：第 i 棵树在高度 h 的柿子数（可能多个）
    vector<vector<short>> cnt(N+1, vector<short>(H+1,0));
    for(int i=1;i<=N;i++){
        int k=readInt();
        for(int j=0;j<k;j++){ int t=readInt(); if(t>=1&&t<=H) cnt[i][t]++; }
    }
    // f[i]：从高度 h 的树 i 往下能吃到的最多柿子（滚动）
    vector<int> f(N+1,0), nf(N+1,0);
    vector<int> best(H+1,0);   // best[h] = max_i f_at_h[i]
    for(int h=1;h<=H;h++){
        int fromJump = (h-D>=0)? best[h-D] : 0;
        int mx=0;
        for(int i=1;i<=N;i++){
            int prev=f[i];     // f at h-1
            int v=max(prev, fromJump) + cnt[i][h];
            nf[i]=v;
            if(v>mx) mx=v;
        }
        f.swap(nf);
        best[h]=mx;
    }
    int ans=0;
    for(int i=1;i<=N;i++) ans=max(ans, f[i]);
    printf("%d\n", ans);
    return 0;
}
