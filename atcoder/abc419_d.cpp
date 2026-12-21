#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);static char S[500005],T[500005];scanf("%s %s",S,T);static int d[500005];for(int i=0;i<M;i++){int l,r;scanf("%d %d",&l,&r);d[l]^=1;d[r+1]^=1;}int cur=0;for(int i=1;i<=N;i++){cur^=d[i];if(cur){char tmp=S[i-1];S[i-1]=T[i-1];T[i-1]=tmp;}}printf("%s\n",S);return 0;}
