#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;string s;cin>>s;
 long long t=0,a=0;
 for(int i=0;i<N;i++){if(s[i]=='T')t++;else a++;}
 vector<int>R(M);
 for(int i=0;i<M;i++)cin>>R[i];
 for(int i=0;i<M;i++){int p=R[i]-1;
  if(s[p]=='T'){t--;a++;s[p]='A';}else{a--;t++;s[p]='T';}
  if(t==0||a==0){cout<<i+1<<endl;return 0;}}
 cout<<-1<<endl;return 0;}
