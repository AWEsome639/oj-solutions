#include <cstdio>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> h(n), l(n), r(n);
    vector<ll> xs;
    for(int i=0;i<n;i++){
        if(scanf("%lld %lld %lld",&h[i],&l[i],&r[i])!=3) return 0;
        xs.push_back(l[i]); xs.push_back(r[i]);
    }
    if(n==0){ printf("0\n"); return 0; }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int K=xs.size();
    // 每个区间 [xs[k], xs[k+1]) 的最大高度
    vector<ll> H(K-1, 0);
    vector<vector<int>> starts(K), ends(K);
    map<ll,int> idx;
    for(int k=0;k<K;k++) idx[xs[k]]=k;
    for(int i=0;i<n;i++){ starts[idx[l[i]]].push_back(i); ends[idx[r[i]]].push_back(i); }
    multiset<ll> act;
    for(int k=0;k<K-1;k++){
        for(int i:ends[k]) act.erase(act.find(h[i]));
        for(int i:starts[k]) act.insert(h[i]);
        H[k] = act.empty()? 0 : *act.rbegin();
    }
    vector<pair<ll,ll>> out;
    ll prev=0;
    if(H[0]!=0){ out.push_back({xs[0],0}); out.push_back({xs[0],H[0]}); prev=H[0]; }
    else { out.push_back({xs[0],0}); prev=0; }
    for(int k=1;k<=K-2;k++){
        if(H[k]!=prev){
            out.push_back({xs[k],prev});
            out.push_back({xs[k],H[k]});
            prev=H[k];
        }
    }
    if(prev!=0) out.push_back({xs[K-1],prev});
    out.push_back({xs[K-1],0});
    printf("%d\n", (int)out.size());
    for(auto&p:out) printf("%lld %lld\n", p.first, p.second);
    return 0;
}
