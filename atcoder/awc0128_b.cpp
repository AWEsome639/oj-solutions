#include <cstdio>
#include <iostream>
#include <string>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,K;cin>>N>>K;string s="";
 for(int i=0;i<N;i++){string t;cin>>t;if(!t.empty())s+=t;}
 int cnt=0;
 for(int i=0;i<K&&i<(int)s.size();i++)if(s[i]=='S')cnt++;
 int ans=cnt;
 for(int i=K;i<(int)s.size();i++){
  if(s[i]=='S')cnt++;
  if(s[i-K]=='S')cnt--;
  if(cnt>ans)ans=cnt;}
 cout<<ans<<endl;return 0;}
