#include <bits/stdc++.h>
int main(){
    int Q; long long A, B;
    if(scanf("%d %lld %lld",&Q,&A,&B)!=3) return 0;
    std::set<long long> P;
    P.insert(A-B); P.insert(A+B);
    for(int q=0;q<Q;q++){
        int t; long long a,b;
        scanf("%d %lld %lld",&t,&a,&b);
        if(t==1){
            P.insert(a-b); P.insert(a+b);
        } else {
            auto it = P.lower_bound(a);
            if(it != P.end() && *it <= b){ printf("0\n"); continue; }
            long long best = LLONG_MAX;
            if(it != P.end()) best = std::min(best, *it - b);
            if(it != P.begin()){ --it; best = std::min(best, a - *it); }
            printf("%lld\n", best);
        }
    }
    return 0;
}
