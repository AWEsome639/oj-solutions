#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int m; scanf("%d",&m);
        vector<pair<int,int>> v(m);
        for(int i=0;i<m;i++) scanf("%d %d",&v[i].first,&v[i].second);
        sort(v.begin(), v.end(), [](const pair<int,int>&a, const pair<int,int>&b){
            if(a.first!=b.first) return a.first<b.first;
            return a.second>b.second;
        });
        multiset<int> tops;
        for(auto &p: v){
            int h=p.second;
            auto it=tops.lower_bound(h);
            if(it==tops.begin()){
                tops.insert(h);
            } else {
                --it;
                tops.erase(it);
                tops.insert(h);
            }
        }
        printf("%d\n", (int)tops.size());
    }
    return 0;
}
