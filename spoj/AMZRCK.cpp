#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    long long f[95];
    f[0]=0; f[1]=1;
    for(int i=2;i<95;i++) f[i]=f[i-1]+f[i-2];
    while(T--){
        int n; scanf("%d",&n);
        // independent sets of a path with n vertices = F(n+2)
        printf("%lld\n", f[n+2]);
    }
    return 0;
}
