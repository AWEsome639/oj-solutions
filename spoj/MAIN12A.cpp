#include <bits/stdc++.h>
using namespace std;
static int a[1000005];
int main(){
    const int MAXN=1000000;
    int filled=1;
    a[1]=1;
    int idx=1;
    for(int v=2; filled<MAXN; v++){
        int len=a[idx++];
        for(int k=0;k<len && filled<MAXN;k++) a[++filled]=v;
    }
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int n; scanf("%d",&n);
        printf("Case #%d: %d\n",tc,a[n]);
    }
    return 0;
}
