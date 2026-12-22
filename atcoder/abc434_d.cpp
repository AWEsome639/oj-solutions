#include <bits/stdc++.h>
using namespace std;
static int df[2002][2002];
static int pf[2002][2002];
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>U(N),D(N),L(N),R(N);
 for(int i=0;i<N;i++){scanf("%d %d %d %d",&U[i],&D[i],&L[i],&R[i]);df[U[i]][L[i]]++;df[D[i]+1][L[i]]--;df[U[i]][R[i]+1]--;df[D[i]+1][R[i]+1]++;}
 for(int r=1;r<=2000;r++)for(int c=1;c<=2000;c++)df[r][c]+=df[r-1][c]+df[r][c-1]-df[r-1][c-1];
 int zero=0;
 for(int r=1;r<=2000;r++)for(int c=1;c<=2000;c++){int v=df[r][c];if(v==0)zero++;pf[r][c]=pf[r-1][c]+pf[r][c-1]-pf[r-1][c-1]+(v==1?1:0);}
 string out;out.reserve(N*10);
 for(int i=0;i<N;i++){int c1=pf[D[i]][R[i]]-pf[U[i]-1][R[i]]-pf[D[i]][L[i]-1]+pf[U[i]-1][L[i]-1];out+=to_string(zero+c1);out+='\n';}
 fwrite(out.data(),1,out.size(),stdout);return 0;}
