#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<pair<int,int> > a((size_t)N);
    for(int i=0;i<N;i++){
        int w,l;
        scanf("%d %d",&w,&l);
        a[(size_t)i]=make_pair(w,l);
    }
    // sort by width desc, length desc
    sort(a.begin(), a.end(), [](const pair<int,int>&x, const pair<int,int>&y){
        if(x.first!=y.first) return x.first>y.first;
        return x.second>y.second;
    });
    // keep frontier: length strictly increasing while width decreases
    vector<pair<int,int> > f;
    int bestLen=-1;
    for(int i=0;i<N;i++){
        if(a[(size_t)i].second>bestLen){
            f.push_back(a[(size_t)i]);
            bestLen=a[(size_t)i].second;
        }
    }
    // now widths are decreasing, lengths increasing; reverse -> widths increasing, lengths decreasing
    reverse(f.begin(), f.end());
    int m=(int)f.size();
    vector<long long> dp((size_t)m+1,0);
    vector<int> q((size_t)m+1,0);
    int head=0, tail=0;
    q[0]=0;
    // line from k: y = L_k * x + dp[k], L_k = f[k].second (length of plot k)
    // dp[i] = min_{k<i} (dp[k] + f[k].second * (long long)f[i-1].first)
    for(int i=1;i<=m;i++){
        long long x=f[(size_t)i-1].first;
        while(tail-head>=1){
            int k1=q[(size_t)head], k2=q[(size_t)head+1];
            long long v1=dp[(size_t)k1]+(long long)f[(size_t)k1].second*x;
            long long v2=dp[(size_t)k2]+(long long)f[(size_t)k2].second*x;
            if(v2<=v1) head++; else break;
        }
        int k=q[(size_t)head];
        dp[(size_t)i]=dp[(size_t)k]+(long long)f[(size_t)k].second*x;
        // insert i
        while(tail>head){
            int k1=q[(size_t)tail-1], k2=q[(size_t)tail];
            // slopes: f[.].second, decreasing with index
            long long m1=f[(size_t)k1].second, m2=f[(size_t)k2].second, m3=f[(size_t)i].second;
            long long b1=dp[(size_t)k1], b2=dp[(size_t)k2], b3=dp[(size_t)i];
            // check if k2 is unnecessary: (b2-b1)/(m1-m2) >= (b3-b2)/(m2-m3)
            // m1>m2>m3 (decreasing), denominators positive
            __int128 lhs=(__int128)(b2-b1)*(m2-m3), rhs=(__int128)(b3-b2)*(m1-m2);
            if(lhs>=rhs) tail--; else break;
        }
        tail++;
        q[(size_t)tail]=i;
    }
    printf("%lld\n", dp[(size_t)m]);
    return 0;
}
