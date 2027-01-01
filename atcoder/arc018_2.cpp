#include <bits/stdc++.h>
using namespace std;
int main(){ int N; cin>>N; vector<long long> x(N),y(N);
  for(int i=0;i<N;i++) cin>>x[i]>>y[i];
  long long ans=0;
  for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) for(int k=j+1;k<N;k++){
    long long cr=(x[j]-x[i])*(y[k]-y[i])-(y[j]-y[i])*(x[k]-x[i]);
    if(cr==0) continue;
    if(((cr%2)+2)%2==0) ans++;
  }
  cout<<ans<<endl;
  return 0; }
