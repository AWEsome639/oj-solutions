#include <cstdio>
#include <iostream>
#include <string>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,Q;cin>>N>>Q;string s;cin>>s;
 long long cnt=0;
 for(int i=0;i+1<N;i++)if(s[i]==s[i+1])cnt++;
 for(int k=0;k<Q;k++){int i;char c;cin>>i>>c;--i;
  if(s[i]!=c){
   if(i>0&&s[i-1]==s[i])cnt--;
   if(i+1<N&&s[i]==s[i+1])cnt--;
   s[i]=c;
   if(i>0&&s[i-1]==s[i])cnt++;
   if(i+1<N&&s[i]==s[i+1])cnt++;
  }
  cout<<cnt<<"\n";}
 return 0;}
