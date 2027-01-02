#include <cstdio>
#include <iostream>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M; cin>>N>>M; int mx=0;
 for(int i=0;i<N;i++){int d;cin>>d;if(d>mx)mx=d;}
 int cnt=0;
 for(int i=0;i<M;i++){string s;int h;cin>>s>>h;if(h>mx)cnt++;}
 cout<<cnt<<endl;return 0;}
