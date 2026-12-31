#include <cstdio>
using namespace std;
long long a[16][16];
int n2;
long long best;
void dfs(int used, long long cur){
    if(used==(1<<n2)-1){ if(cur>best) best=cur; return; }
    int i=0; while(used>>i&1) i++;
    for(int j=i+1;j<n2;j++){
        if(used>>j&1) continue;
        dfs(used|(1<<i)|(1<<j), cur^a[i][j]);
    }
}
int main(){
    int n; scanf("%d",&n);
    n2=2*n;
    for(int i=0;i<n2;i++)
        for(int j=i+1;j<n2;j++)
            scanf("%lld",&a[i][j]);
    best=-1;
    dfs(0,0);
    printf("%lld\n", best);
    return 0;
}
