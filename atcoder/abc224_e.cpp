#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,N; if(scanf("%d %d %d",&H,&W,&N)!=3) return 0;
    vector<int> r(N),c(N),a(N);
    for(int i=0;i<N;i++) scanf("%d %d %d",&r[i],&c[i],&a[i]);
    vector<int> idx(N); for(int i=0;i<N;i++) idx[i]=i;
    sort(idx.begin(),idx.end(),[&](int p,int q){return a[p]>a[q];});
    vector<int> rb(H+1,0), cb(W+1,0), dp(N,0);
    int i=0;
    while(i<N){
        int j=i;
        while(j<N && a[idx[j]]==a[idx[i]]) j++;
        for(int t=i;t<j;t++){
            int id=idx[t];
            dp[id]=max(rb[r[id]], cb[c[id]]);
        }
        for(int t=i;t<j;t++){
            int id=idx[t];
            rb[r[id]]=max(rb[r[id]], dp[id]+1);
            cb[c[id]]=max(cb[c[id]], dp[id]+1);
        }
        i=j;
    }
    for(int k=0;k<N;k++) printf("%d\n",dp[k]);
    return 0;
}
