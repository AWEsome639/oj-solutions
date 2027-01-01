#include <bits/stdc++.h>
using namespace std;
static int bit[500005];
int n;
static void upd(int i){ for(;i<=n;i+=i&(-i)) bit[i]++; }
static int qry(int i){ int s=0; for(;i>0;i-=i&(-i)) s+=bit[i]; return s; }
int main(){
    scanf("%d",&n);
    vector<int> pos(n+1);
    for(int i=1;i<=n;i++){ int b; scanf("%d",&b); pos[b]=i; }
    long long ans=0;
    for(int b=1;b<=n;b++){
        upd(pos[b]);
        long long L=qry(pos[b]);
        long long R=(long long)b-qry(pos[b]-1);
        ans+=L*R;
    }
    printf("%lld\n",ans);
    return 0;
}
