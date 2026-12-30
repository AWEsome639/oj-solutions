#include <cstdio>
#include <algorithm>
using namespace std;
double e[200005], pre[200005];
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    for(int i=1;i<=n;i++){ int p; scanf("%d",&p); e[i]=(p+1)/2.0; pre[i]=pre[i-1]+e[i]; }
    double best=0;
    for(int i=k;i<=n;i++) best=max(best, pre[i]-pre[i-k]);
    printf("%.12f\n", best);
    return 0;
}
