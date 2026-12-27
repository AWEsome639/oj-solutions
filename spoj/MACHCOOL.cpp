#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M;
        scanf("%d %d",&N,&M);
        vector<int> d(N);
        for(int i=0;i<N;i++) scanf("%d",&d[i]);
        sort(d.begin(), d.end());
        auto can=[&](int gap)->bool{
            multiset<int> last;
            for(int t: d){
                auto it=last.upper_bound(t-gap);
                if(it!=last.begin()){
                    --it; last.erase(it);
                }
                last.insert(t);
                if((int)last.size()>M) return false;
            }
            return true;
        };
        int lo=0, hi=86400;
        while(lo<hi){
            int mid=(lo+hi+1)/2;
            if(can(mid)) lo=mid; else hi=mid-1;
        }
        printf("%d\n", lo);
    }
    return 0;
}
