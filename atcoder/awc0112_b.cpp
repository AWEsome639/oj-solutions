#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;ll K;cin>>N>>M>>K;vector<ll>D(N+1);for(int i=1;i<=N;i++)cin>>D[i];
 map<int,ll>st;for(int j=0;j<M;j++){int p;ll s;cin>>p>>s;st[p]=s;}
 ll cur=K;bool ok=true;
 for(int i=1;i<=N;i++){
  if(cur<=0){ok=false;break;}
  cur-=D[i];
  auto it=st.find(i);
  if(it!=st.end()){if(it->second>cur)cur=it->second;}
 }
 cout<<(ok?"Yes":"No")<<endl;return 0;}
