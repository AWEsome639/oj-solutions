#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<int> a(n), b(n);
        for(int i=0;i<n;i++) scanf("%d",&a[i]);
        for(int i=0;i<n;i++) scanf("%d",&b[i]);
        vector<pair<int,int>> p(n);
        for(int i=0;i<n;i++) p[i]={a[i], b[i]};
        sort(p.begin(), p.end());
        vector<int> tails;
        for(auto &pr: p){
            int bv=pr.second;
            auto it=upper_bound(tails.begin(), tails.end(), bv);
            if(it==tails.end()) tails.push_back(bv);
            else *it=bv;
        }
        printf("%d\n", (int)tails.size());
    }
    return 0;
}
