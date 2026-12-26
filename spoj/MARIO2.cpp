#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        long long m,k; scanf("%lld %lld",&m,&k);
        double p=1.0/(double)(k*(m+1)+1);
        printf("Case #%d: %.8f\n",tc,p);
    }
    return 0;
}
