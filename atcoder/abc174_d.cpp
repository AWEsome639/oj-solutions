#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);string s;cin>>s;int cnt=0;for(char c:s)if(c=='R')cnt++;int w=0;for(int i=0;i<cnt;i++)if(s[i]=='W')w++;printf("%d\n",w);}
