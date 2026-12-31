#include <cstdio>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    long long c[3]={0,0,0};
    long long ans=1, MOD=1000000007;
    for(int i=0;i<n;i++){
        long long a; scanf("%lld",&a);
        int cnt=0, idx=-1;
        for(int j=0;j<3;j++) if(c[j]==a){ cnt++; if(idx<0) idx=j; }
        ans = ans*cnt%MOD;
        if(idx>=0) c[idx]++;
    }
    printf("%lld\n", ans);
    return 0;
}
