#include <cstdio>
#include <vector>
int main(){
    int n,m; long long K;
    if(scanf("%d %d %lld",&n,&m,&K)!=3) return 0;
    std::vector<long long> A(n); std::vector<char> eat(n,0);
    for(int i=0;i<n;i++) if(scanf("%lld",&A[i])!=1) return 0;
    long long win=0;
    for(int i=0;i<n;i++){
        int out=i-m; if(out>=0 && eat[out]) win-=A[out];
        if(win+A[i]<=K){ eat[i]=1; win+=A[i]; printf("Yes\n"); }
        else printf("No\n");
    }
    return 0;
}
