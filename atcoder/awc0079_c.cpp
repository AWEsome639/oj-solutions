#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;
if(!(cin>>N>>Q)) return 0;
vector<long long> A(N+1), B(N+1), d(N+1);
for(int i=1;i<=N;i++){ cin>>A[i]>>B[i]; d[i]=B[i]-A[i]; }
vector<long long> pre(N+1,0);
for(int i=1;i<=N;i++) pre[i]=pre[i-1]+d[i];
for(int q=0;q<Q;q++){
  int tp; cin>>tp;
  if(tp==1){
    int i; long long a,b; cin>>i>>a>>b;
    A[i]=a; B[i]=b; d[i]=b-a;
    for(int j=i;j<=N;j++) pre[j]=pre[j-1]+d[j];
  } else {
    long long dd; cin>>dd;
    long long G=pre[N];
    long long best=-1;
    if(G>0){
      for(int p=0;p<N;p++){
        long long t;
        if(pre[p]>=dd) t=p;
        else {
          long long need=dd-pre[p];
          long long qq=(need+G-1)/G;
          t=qq*(long long)N+p;
        }
        if(best<0||t<best) best=t;
      }
    } else {
      for(int p=0;p<N;p++){ if(pre[p]>=dd){ best=p; break; } }
    }
    cout<<best<<'\n';
  }
}
return 0;}
