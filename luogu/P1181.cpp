#include <cstdio>
using namespace std;
int main(){
    int n; long long m;
    if(scanf("%d %lld",&n,&m)!=2)return 0;
    long long cur=0, cnt=1;
    for(int i=0;i<n;i++){
        long long x; if(scanf("%lld",&x)!=1) return 0;
        if(cur+x<=m) cur+=x;
        else { cnt++; cur=x; }
    }
    printf("%lld\n", cnt);
    return 0;
}
