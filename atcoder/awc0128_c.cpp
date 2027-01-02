#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;vector<ll>W(N);
 for(int i=0;i<N;i++)cin>>W[i];
 ll C=0;bool first=true;
 for(int i=0;i<M;i++){ll c;cin>>c;if(first||c<C){C=c;first=false;}}
 ll ans=0;ll sum=0;int l=0;
 for(int r=0;r<N;r++){sum+=W[r];
  while(sum>C&&l<=r){sum-=W[l];l++;}
  if(sum<=C)ans+=(r-l+1);}
 cout<<ans<<endl;return 0;}
