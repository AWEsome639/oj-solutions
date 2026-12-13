#include <bits/stdc++.h>
using namespace std;
int main(){
    long long K; scanf("%lld",&K);
    vector<int> comps;
    while(K>0){
        long long s=1;
        while(s*(s-1)/2 <= K) s++;
        s--;
        if(s<2){ comps.push_back(2); K--; continue; }
        K -= s*(s-1)/2;
        comps.push_back((int)s);
    }
    vector<pair<int,int>> edges;
    int V=0;
    vector<int> starts;
    for(int s: comps){ starts.push_back(V+1); V+=s; }
    for(int ci=0; ci<(int)comps.size(); ci++){
        int s=comps[ci], st=starts[ci];
        if(s==2){
            edges.push_back({st,st+1});
            edges.push_back({st+1,st});
        } else {
            for(int i=0;i<s;i++) edges.push_back({st+i, st+(i+1)%s});
        }
    }
    for(int ci=1; ci<(int)comps.size(); ci++){
        edges.push_back({starts[ci-1], starts[ci]+comps[ci]-1});
    }
    printf("%d %d\n",V,(int)edges.size());
    for(auto e:edges) printf("%d %d\n",e.first,e.second);
    return 0;
}
// Time: O(sqrt(K)), Memory: O(sqrt(K))
