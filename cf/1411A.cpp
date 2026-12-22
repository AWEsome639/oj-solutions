#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int n;char s[300];scanf("%d %s",&n,s);int len=strlen(s),cnt=0;for(int i=len-1;i>=0&&s[i]==')';--i)cnt++;puts(cnt>n/2?"Yes":"No");}return 0;}
