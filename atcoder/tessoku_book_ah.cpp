
#include <bits/stdc++.h>
using namespace std;
int main(){int N,X,Y;if(scanf("%d %d %d",&N,&X,&Y)!=3)return 0;vector<int>A(N);int mx=0;
for(int i=0;i<N;i++){scanf("%d",&A[i]);mx=max(mx,A[i]);}
vector<int> g(mx+1,0);
for(int a=0;a<=mx;a++){if(a<X){g[a]=0;continue;}
 int has[4]={0,0,0,0};has[g[a-X]]=1;if(a>=Y)has[g[a-Y]]=1;
 int m=0;while(m<4&&has[m])m++;g[a]=m;}
int x=0;for(int i=0;i<N;i++)x^=g[A[i]];
printf("%s\n",x?"First":"Second");return 0;}
