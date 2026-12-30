#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){string s,t;if(!(cin>>s))return 0;if(!(cin>>t))return 0;int n=s.size();if((int)t.size()!=n){printf("-1\n");return 0;}int res=-1;for(int k=0;k<n;k++){string u=s.substr(n-k)+s.substr(0,n-k);if(u==t){res=k;break;}}printf("%d\n",res);return 0;}
