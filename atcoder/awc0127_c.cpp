#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;ll K;cin>>N>>M>>K;
 ll mx=0;
 // greedy read streaming: count groups
 ll cur=0;int g=0;
 for(int i=0;i<N;i++){ll a;cin>>a;if(a>mx)mx=a;
  if(cur+a>K){g++;cur=a;}else cur+=a;}
 if(N>0)g++;
 bool ok=(mx<=K)&&(g<=M);
 cout<<(ok?"No":"Yes")<<endl;return 0;}
