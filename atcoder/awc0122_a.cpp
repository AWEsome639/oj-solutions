#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;vector<char>k(N,0);k[0]=1;int cnt=1;
 for(int i=0;i<M;i++){int a,b;cin>>a>>b;if(k[a]&&!k[b]){k[b]=1;cnt++;}}
 cout<<cnt<<endl;return 0;}
