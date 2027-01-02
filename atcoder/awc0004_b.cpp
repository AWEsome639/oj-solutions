#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T; if(scanf("%d %lld",&N,&T)!=2) return 0;
    long long sum=0;
    for(int i=0;i<N;i++){ long long A,B; scanf("%lld %lld",&A,&B); long long use=B*T; long long v=A-use; if(v>0) sum+=v; }
    printf("%lld\n",sum);
    return 0;
}
