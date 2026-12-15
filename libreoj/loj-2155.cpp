#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    int W=(n+64)/64;
    vector<unsigned long long> bits((size_t)(n+1)*W, 0);
    vector<int> deg(n+1,0);
    for(int i=1;i<=n;i++){
        int k; scanf("%d",&k);
        deg[i]=k;
        for(int t=0;t<k;t++){
            int j; scanf("%d",&j);
            bits[(size_t)i*W + (j>>6)] |= 1ULL << (j&63);
        }
    }
    auto isAdj=[&](int u,int v)->int{
        return (int)((bits[(size_t)u*W + (v>>6)] >> (v&63)) & 1ULL);
    };
    vector<int> ord(n);
    for(int i=0;i<n;i++) ord[i]=i+1;
    sort(ord.begin(), ord.end(), [&](int a,int b){
        if(deg[a]!=deg[b]) return deg[a]>deg[b];
        return a<b;
    });
    int m=0;
    for(int i=1;i<=n;i++){
        if(deg[ord[i-1]] >= i-1) m=i;
    }
    long long sumFirst=0, sumRest=0;
    for(int i=0;i<m;i++) sumFirst += deg[ord[i]];
    for(int i=m;i<n;i++) sumRest += deg[ord[i]];
    if(sumFirst != 1LL*m*(m-1) + sumRest){
        printf("0\n");
        return 0;
    }
    vector<int> K(ord.begin(), ord.begin()+m);
    vector<int> S(ord.begin()+m, ord.end());
    int ksz=(int)K.size(), ssz=(int)S.size();
    vector<int> degS(ksz,0), degK(ssz,0);
    for(int i=0;i<ksz;i++){
        int u=K[i]; int c=0;
        for(int j=0;j<ssz;j++) c += isAdj(u,S[j]);
        degS[i]=c;
    }
    for(int j=0;j<ssz;j++){
        int v=S[j]; int c=0;
        for(int i=0;i<ksz;i++) c += isAdj(v,K[i]);
        degK[j]=c;
    }
    long long ans=0;
    if(ksz>0 && ssz>0) ans++;
    if(ksz>=2){
        for(int i=0;i<ksz;i++) if(degS[i]==0) ans++;
    }
    if(ssz>=2){
        for(int j=0;j<ssz;j++) if(degK[j]==ksz) ans++;
    }
    for(int i=0;i<ksz;i++){
        int u=K[i];
        for(int j=0;j<ssz;j++){
            int v=S[j];
            int a=isAdj(u,v);
            if(degS[i]-a==0 && degK[j]-a==ksz-1) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
