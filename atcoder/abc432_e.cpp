#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int M=500002;
ll bc[M+2]; ll bs[M+2];
void upd(int idx,ll c,ll s){for(int i=idx+1;i<=M;i+=i&-i){bc[i]+=c;bs[i]+=s;}}
void qry(int idx,ll&c,ll&s){c=0;s=0;for(int i=idx+1;i>0;i-=i&-i){c+=bc[i];s+=bs[i];}}
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<int>A(N+1);for(int i=1;i<=N;i++){scanf("%d",&A[i]);upd(A[i],1,A[i]);}
 string out;out.reserve(Q*12);
 for(int qi=0;qi<Q;qi++){int t;scanf("%d",&t);if(t==1){int x,y;scanf("%d %d",&x,&y);int old=A[x];if(old!=y){upd(old,-1,-old);upd(y,1,y);A[x]=y;}}
  else{int l,r;scanf("%d %d",&l,&r);ll ans;
    if(l>=r){ans=(ll)N*l;} else { ll c1,s1,c2,s2,c3,s3;
      qry(l,c1,s1); // counts/sum <= l
      qry(r-1,c2,s2); // <= r-1
      qry(M-1,c3,s3); // all
      ans=(ll)l*c1 + (s2-s1) + (ll)r*(N-c2);
    }
    out+=to_string(ans);out+='\n';}
 }
 fwrite(out.data(),1,out.size(),stdout);return 0;}
