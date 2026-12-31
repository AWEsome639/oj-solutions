#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 1;
    vector<long long> a(N);
    for(int i=0;i<N;i++) scanf("%lld",&a[i]);
    for(int i=0;i<N;i++) if(a[i]==0){ printf("%d\n",N); return 0; }
    int l=0, ans=0; __int128 prod=1;
    for(int r=0;r<N;r++){
        prod=(__int128)prod*a[r];
        while(prod>(__int128)K && l<=r){ prod/=a[l]; l++; }
        if(prod>(__int128)K){ l=r+1; prod=1; continue; }
        ans=max(ans,r-l+1);
    }
    printf("%d\n",ans);
    return 0;
}
