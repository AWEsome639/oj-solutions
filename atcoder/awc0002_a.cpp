#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    int ans=-1;
    for(int i=1;i<=N;i++){ long long a; scanf("%lld",&a); if(a==K&&ans<0) ans=i; }
    printf("%d\n",ans);
    return 0;
}
