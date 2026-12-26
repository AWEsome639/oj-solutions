#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int b; scanf("%d",&b);
        vector<pair<long long,int>> v(b);
        for(int i=0;i<b;i++){
            long long x; scanf("%lld",&x);
            v[i]={x,i};
        }
        sort(v.begin(), v.end());
        int best=1, cur=1;
        for(int i=1;i<b;i++){
            if(v[i].second > v[i-1].second) cur++;
            else cur=1;
            best=max(best,cur);
        }
        printf("%d\n", b-best);
    }
    return 0;
}
