#include <bits/stdc++.h>
using namespace std;
int main(){
    long long a[4];
    int tc=1;
    while(scanf("%lld %lld %lld %lld",&a[0],&a[1],&a[2],&a[3])==4){
        sort(a,a+4);
        printf("Case %d: %lld\n", tc++, a[2]+a[3]);
    }
    return 0;
}
