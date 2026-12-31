#include <cstdio>
#include <vector>
using namespace std;
int main(){
    const int LIM=23;
    // perfect powers <= LIM with x>=2,y>=2
    vector<int> coin;
    for(int x=2;(long long)x*x<=LIM;x++){
        long long v=(long long)x*x;
        while(v<=LIM){ coin.push_back((int)v); v*=x; }
    }
    vector<char> reach(LIM+1,0); reach[0]=1;
    for(int s=1;s<=LIM;s++) for(size_t i=0;i<coin.size();i++) if(coin[i]<=s && reach[s-coin[i]]){ reach[s]=1; break; }
    vector<long long> pre(LIM+1,0);
    for(int s=1;s<=LIM;s++) pre[s]=pre[s-1]+(reach[s]?1:0);
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long a,b; scanf("%lld %lld",&a,&b);
        long long cnt=0;
        long long hi = b<LIM? b: LIM;
        if(a<=hi) cnt += pre[hi]-pre[a-1];
        long long lo = a>LIM? a: LIM+1;
        if(b>=lo) cnt += b-lo+1;
        printf("%lld\n",cnt);
    }
    return 0;
}
