
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;string s;cin>>s;
bool ok=false;for(int i=0;i+2<N;i++)if(s[i]==s[i+1]&&s[i+1]==s[i+2])ok=true;
printf("%s\n",ok?"Yes":"No");return 0;}
