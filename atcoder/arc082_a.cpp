#include <cstdio>
#include <algorithm>
using namespace std;
int f[100005];
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++){ int a; scanf("%d",&a); if(a<=100000) f[a]++; }
    int best=0;
    for(int x=0;x<=100000;x++){
        int s=f[x];
        if(x>0) s+=f[x-1];
        if(x<100000) s+=f[x+1];
        best=max(best,s);
    }
    printf("%d\n",best);
    return 0;
}
