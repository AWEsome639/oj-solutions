#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    long long sum=0, mind=LLONG_MAX; int cnt=0;
    for(int i=0;i<n;i++){
        long long a,b; scanf("%lld %lld",&a,&b);
        sum += max(a,b);
        long long d = a>b ? a-b : b-a;
        if(a>b) cnt++;
        if(d<mind) mind=d;
    }
    if(cnt&1) sum -= mind;
    printf("%lld\n",sum);
    return 0;
}
