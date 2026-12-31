#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,D; if(scanf("%d %d %d",&H,&W,&D)!=3) return 1;
    int N=H*W;
    vector<int> pi(N+1),pj(N+1);
    for(int i=1;i<=H;i++)for(int j=1;j<=W;j++){int a;scanf("%d",&a);pi[a]=i;pj[a]=j;}
    vector<long long> pre(N+1,0);
    for(int x=1;x<=N;x++){
        if(x-D>=1) pre[x]=pre[x-D]+llabs((long long)pi[x]-pi[x-D])+llabs((long long)pj[x]-pj[x-D]);
        else pre[x]=0;
    }
    int Q;scanf("%d",&Q);
    while(Q--){int L,R;scanf("%d %d",&L,&R);printf("%lld\n",pre[R]-pre[L]);}
    return 0;
}
