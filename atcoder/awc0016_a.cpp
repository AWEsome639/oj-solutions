#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    long long cnt=0,sum=0;
    for(int i=0;i<N;i++){ long long a,b; scanf("%lld %lld",&a,&b); if(a>b){ cnt++; sum+=a-b; } }
    printf("%lld %lld\n",cnt,sum);
    return 0;
}
