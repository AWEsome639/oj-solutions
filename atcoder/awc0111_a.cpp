#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K;cin>>N>>M>>K;int ans=0;
 for(int i=0;i<N;i++){vector<int> v(M);for(int j=0;j<M;j++)cin>>v[j];
  long long sum=0;for(int x:v)sum+=x;long long den;
  if(M>=3){sort(v.begin(),v.end());long long s=0;for(int j=1;j<M-1;j++)s+=v[j];sum=s;den=M-2;}
  else den=M;
  long long sc=sum/den;if(sc<K)ans++;}
 cout<<ans<<endl;return 0;}
