#include <cstdio>
#include <iostream>
#include <string>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;string s;cin>>s;
 int cur=0,best=0;
 for(int i=0;i<N;i++){if(s[i]=='W'){cur++;if(cur>best)best=cur;}else cur=0;}
 cout<<best<<endl;return 0;}
