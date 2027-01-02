#include <bits/stdc++.h>
using namespace std;
int N; vector<int> S, ans;
int solve(int l, int len){
  if(len==1) return l;
  int half=len/2;
  int L=solve(l,half), R=solve(l+half,half);
  int rnd=0, t=len; while(t>1){ t/=2; rnd++; }
  if(S[L]>S[R]){ ans[R]=rnd; return L; }
  else { ans[L]=rnd; return R; }
}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 if(!(cin>>N)) return 0;
 S.assign(N+1,0); ans.assign(N+1,0);
 for(int i=1;i<=N;i++) cin>>S[i];
 int w=solve(1,N); ans[w]=0;
 for(int i=1;i<=N;i++){ if(i>1) cout<<" "; cout<<ans[i]; }
 cout<<"\n"; return 0;}
