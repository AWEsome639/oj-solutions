#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<long long> a(n+1);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    vector<int> depth(n+1,0);
    for(int i=2;i<=n;i++){ int p; scanf("%d",&p); depth[i]=depth[p]+1; }
    int mx=0; for(int i=1;i<=n;i++) if(depth[i]>mx) mx=depth[i];
    vector<long long> s(mx+1,0);
    for(int i=1;i<=n;i++) s[depth[i]]+=a[i];
    int d=mx;
    while(d>0 && s[d]==0) d--;
    if(s[d]>0) printf("+\n");
    else if(s[d]<0) printf("-\n");
    else printf("0\n");
    return 0;
}
