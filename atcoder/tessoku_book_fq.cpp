#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; long long L,K;
  if(scanf("%d %lld %lld",&N,&L,&K)!=3) return 0;
  vector<ll> A(N+1),C(N+1);
  for(int i=1;i<=N;i++) scanf("%lld %lld",&A[i],&C[i]);
  if(L<=K){ printf("0\n"); return 0; }
  ll prev=0; bool ok=true;
  for(int i=1;i<=N;i++){ if(A[i]-prev>K) ok=false; prev=A[i]; }
  if(L-prev>K) ok=false;
  if(!ok){ printf("-1\n"); return 0; }
  int n=N+1;
  vector<ll> P(n),PR(n);
  P[0]=0; PR[0]=0;
  for(int i=1;i<=N;i++){ P[i]=A[i]; PR[i]=C[i]; }
  vector<int> nxt(n,-1);
  vector<int> st;
  for(int i=n-1;i>=0;i--){
    while(!st.empty() && PR[st.back()]>=PR[i]) st.pop_back();
    while(!st.empty() && P[st.back()]-P[i]>K) st.pop_back();
    if(!st.empty()) nxt[i]=st.back();
    st.push_back(i);
  }
  ll fuel=K, cost=0;
  for(int i=0;i<=N;i++){
    ll distToGoal=L-P[i];
    ll tgt;
    if(nxt[i]>=0) tgt=P[nxt[i]]-P[i]; else tgt=K;
    if(distToGoal<=K && distToGoal<tgt) tgt=distToGoal;
    if(tgt>K) tgt=K;
    if(fuel<tgt){ cost+=(tgt-fuel)*PR[i]; fuel=tgt; }
    if(i<N) fuel-=(P[i+1]-P[i]);
  }
  printf("%lld\n",cost);
  return 0;
}
