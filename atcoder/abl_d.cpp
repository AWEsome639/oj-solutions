#include <bits/stdc++.h>
using namespace std;
const int VMAX=300000;
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    int size=1; while(size<VMAX+2) size<<=1;
    vector<int> seg(2*size,0);
    int ans=0;
    for(int i=0;i<N;i++){
        int a; scanf("%d",&a);
        int lo=max(0,a-K), hi=min(VMAX,a+K);
        int best=0;
        for(int l=lo+size,r=hi+size;l<=r;l>>=1,r>>=1){
            if(l&1) best=max(best,seg[l++]);
            if(!(r&1)) best=max(best,seg[r--]);
        }
        int val=best+1;
        for(int p=a+size;p>=1;p>>=1) seg[p]=max(seg[p],val);
        ans=max(ans,val);
    }
    printf("%d\n",ans);
    return 0;
}
