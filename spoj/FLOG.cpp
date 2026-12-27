#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d", &T) != 1) return 0;
    for(int tc = 1; tc <= T; ++tc){
        unsigned long long B, N;
        scanf("%llu %llu", &B, &N);
        if(B <= 1 || N == 0){
            printf("Case %d: Math Error!\n", tc);
        } else {
            long double x = logl((long double)N) / logl((long double)B);
            printf("Case %d: %.5Lf\n", tc, x);
        }
    }
    return 0;
}
