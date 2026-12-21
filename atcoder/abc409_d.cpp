#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N;char buf[100005];scanf("%d %s",&N,buf);string s(buf);
 int i=-1;for(int k=0;k+1<N;k++)if(s[k]>s[k+1]){i=k;break;}
 if(i==-1){printf("%s\n",s.c_str());continue;}
 int r=i;for(int k=i+1;k<N;k++){if(s[k]<=s[i])r=k;else break;}
 string res=s.substr(0,i)+s.substr(i+1,r-i)+s[i]+s.substr(r+1);
 printf("%s\n",res.c_str());
}}
