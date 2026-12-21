#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<char> b(N+2,0);long long seg=0;string out;out.reserve(Q*4);
 for(int i=0;i<Q;i++){int p;scanf("%d",&p);int L=b[p-1],R=b[p+1];
   if(!b[p]){ b[p]=1; seg += 1 - L - R; } else { b[p]=0; seg += -1 + L + R; }
   out+=to_string(seg); out+='\n';
 }
 fputs(out.c_str(),stdout); return 0;}
