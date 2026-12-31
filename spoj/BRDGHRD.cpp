#include <bits/stdc++.h>
using namespace std;
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<pair<int,int>> p(n);
        for(int i=0;i<n;i++) scanf("%d",&p[i].first);
        for(int i=0;i<n;i++) scanf("%d",&p[i].second);
        sort(p.begin(),p.end(),[](const pair<int,int>&u,const pair<int,int>&v){
            if(u.first!=v.first) return u.first<v.first;
            return u.second<v.second;
        });
        vector<int> tail;
        for(int i=0;i<n;i++){
            int y=p[i].second;
            auto it=upper_bound(tail.begin(),tail.end(),y);
            if(it==tail.end()) tail.push_back(y); else *it=y;
        }
        printf("%d\n",(int)tail.size());
    }
    return 0;
}
