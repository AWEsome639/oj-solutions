#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        long double rate=0;
        for(int i=0;i<n;i++){
            int x; scanf("%d",&x);
            rate += 1.0L/(long double)x;
        }
        long double ans = 1.0L/rate;
        printf("%.10Lf\n", ans);
    }
    return 0;
}
