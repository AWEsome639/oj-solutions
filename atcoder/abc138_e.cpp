#include <bits/stdc++.h>
using namespace std;
int nx[100005][26];
int main(){string s,t;cin>>s>>t;int n=s.size();for(int c=0;c<26;c++)nx[n][c]=-1;for(int i=n-1;i>=0;i--){for(int c=0;c<26;c++)nx[i][c]=nx[i+1][c];nx[i][s[i]-'a']=i;}
long long last=-1;bool ok=true;for(char ch:t){int c=ch-'a';long long nxtAbs=last+1;int startIn=(int)(nxtAbs%n);long long blockBase=nxtAbs-startIn;int p=nx[startIn][c];if(p<0){p=nx[0][c];if(p<0){ok=false;break;}last=blockBase+n+p;}else last=blockBase+p;}if(!ok)printf("-1\n");else printf("%lld\n",last+1);}
