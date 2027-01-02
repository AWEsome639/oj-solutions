#include <bits/stdc++.h>
using namespace std;
int N;
char s[24];
int main(){if(scanf("%d",&N)!=1)return 0;
 if(N%2){return 0;}
 for(long long m=0;m<(1LL<<N);m++){
   int op=0,cl=0;bool ok=true;
   for(int i=0;i<N;i++){int b=(m>>(N-1-i))&1; if(b==0){s[i]='(';op++;} else {s[i]=')';cl++; if(cl>op){ok=false;break;}}}
   if(!ok||op!=cl)continue;
   s[N]='\0';printf("%s\n",s);
 }
 return 0;}
