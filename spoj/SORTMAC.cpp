#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<pair<long long,int>> v(n);
        for(int i=0;i<n;i++){ long long x; scanf("%lld",&x); v[i]={x,i}; }
        sort(v.begin(),v.end());
        int best=1;
        int run=1;
        for(int i=1;i<n;i++){
            if(v[i].second>v[i-1].second) run++;
            else run=1;
            if(run>best) best=run;
        }
        printf("%d\n", n-best);
    }
    return 0;
}
