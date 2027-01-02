#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;cin>>N>>M;vector<long long>col(M,-1);bool ok=true;
 for(int i=0;i<N;i++)for(int j=0;j<M;j++){long long x;cin>>x;
  if(x==-1)continue;
  if(col[j]==-1)col[j]=x;else if(col[j]!=x)ok=false;}
 cout<<(ok?"Yes":"No")<<endl;return 0;}
