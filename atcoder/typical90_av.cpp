#include <bits/stdc++.h>
using namespace std;
int SZ;
vector<long long> cnt, sm; vector<long long> val;
void add(int rank,int dc,long long ds){
    int p=rank+SZ; cnt[p]+=dc; sm[p]+=ds;
    p>>=1;
    while(p){cnt[p]=cnt[2*p]+cnt[2*p+1];sm[p]=sm[2*p]+sm[2*p+1];p>>=1;}
}
long long topSum(long long m){
    if(m<=0)return 0;
    int node=1; long long res=0;
    while(node<SZ){
        int r=2*node+1;
        if(cnt[r]>=m){node=r;}
        else {res+=sm[r];m-=cnt[r];node=2*node;}
    }
    res+=m*val[node-SZ];
    return res;
}
int main(){
    int N; long long K;
    if(scanf("%d %lld",&N,&K)!=2)return 0;
    vector<long long>A(N),B(N),D(N);
    for(int i=0;i<N;i++)scanf("%lld %lld",&A[i],&B[i]);
    vector<long long>bv=B; sort(bv.begin(),bv.end()); bv.erase(unique(bv.begin(),bv.end()),bv.end());
    int M=bv.size(); SZ=1; while(SZ<M)SZ<<=1;
    cnt.assign(2*SZ,0); sm.assign(2*SZ,0); val.assign(SZ,0);
    for(int i=0;i<M;i++)val[i]=bv[i];
    vector<int>rk(N);
    for(int i=0;i<N;i++){rk[i]=lower_bound(bv.begin(),bv.end(),B[i])-bv.begin();}
    for(int i=0;i<N;i++)D[i]=A[i]-B[i];
    vector<int>ord(N); for(int i=0;i<N;i++)ord[i]=i;
    sort(ord.begin(),ord.end(),[&](int x,int y){return D[x]>D[y];});
    for(int i=0;i<N;i++)add(rk[i],1,B[i]);
    vector<long long>preA(N+1,0);
    for(int i=0;i<N;i++)preA[i+1]=preA[i]+A[ord[i]];
    long long ans=0;
    for(int k=0;k<=N;k++){
        long long m=K-2LL*k;
        if(m<0)break;
        if(m<=N-k){
            long long v=preA[k]+topSum(m);
            if(v>ans)ans=v;
        }
        if(k<N)add(rk[ord[k]],-1,-B[ord[k]]);
    }
    printf("%lld\n",ans);
    return 0;
}
