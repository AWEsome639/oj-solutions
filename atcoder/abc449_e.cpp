#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int M; vector<int> bit;
void add(int i,int v){for(;i<=M;i+=i&-i)bit[i]+=v;}
int kth(int r){int idx=0;int mask=1;while((mask<<1)<=M)mask<<=1;for(int step=mask;step;step>>=1){int nxt=idx+step;if(nxt<=M&&bit[nxt]<r){idx=nxt;r-=bit[nxt];}}return idx+1;}
int main(){int N;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>A(N+1);vector<int> c(M+1,0);for(int i=1;i<=N;i++){scanf("%d",&A[i]);c[A[i]]++;}
 int maxC=0;for(int v=1;v<=M;v++)if(c[v]>maxC)maxC=c[v];
 vector<int> cntC(maxC+1,0);for(int v=1;v<=M;v++)cntC[c[v]]++;
 vector<ll> cum(maxC+1);ll B=0,S=0;for(int k=0;k<=maxC;k++){B+=cntC[k];S+=B;cum[k]=S;}
 int Q;scanf("%d",&Q);vector<ll>ans(Q);vector<int> kq(Q,-1),rk(Q,0);
 for(int qi=0;qi<Q;qi++){ll X;scanf("%lld",&X);if(X<=N){ans[qi]=A[X];continue;}ll t=X-N;
   if(t>cum[maxC]){ans[qi]=(t-cum[maxC]-1)%M+1;continue;}
   int k=(int)(lower_bound(cum.begin(),cum.end(),t)-cum.begin());
   ll prev=k?cum[k-1]:0;rk[qi]=(int)(t-prev);kq[qi]=k;}
 vector<vector<int>> byC(maxC+1);for(int v=1;v<=M;v++)byC[c[v]].push_back(v);
 vector<int> ord;ord.reserve(Q);for(int qi=0;qi<Q;qi++)if(kq[qi]>=0)ord.push_back(qi);
 sort(ord.begin(),ord.end(),[&](int a,int b){return kq[a]<kq[b];});
 bit.assign(M+1,0);int cur=-1;
 for(size_t oi=0;oi<ord.size();oi++){int qi=ord[oi];int k=kq[qi];while(cur<k){cur++;for(size_t j=0;j<byC[cur].size();j++)add(byC[cur][j],1);}ans[qi]=kth(rk[qi]);}
 string out;out.reserve((size_t)Q*8);for(int qi=0;qi<Q;qi++){out+=to_string(ans[qi]);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
