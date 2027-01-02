#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<int>S(N+1);for(int i=1;i<=N;i++)scanf("%d",&S[i]);string out;out.reserve(4*Q);for(int i=0;i<Q;i++){int a,b;scanf("%d %d",&a,&b);out+= (S[a]>S[b]?"Yes\n":"No\n");}fputs(out.c_str(),stdout);return 0;}