#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(scanf("%d",&N)!=1)return 0;
 static char s[200005]; string pat="tanabata"; int best=-1,bi=1;
 for(int i=1;i<=N;i++){ scanf("%s",s); string t(s); int c=0; size_t p=0;
  while(true){ p=t.find(pat,p); if(p==string::npos) break; c++; p++; }
  if(c>best){best=c;bi=i;} }
 printf("%d\n",bi); return 0;}
