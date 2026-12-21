#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<int>A(N);for(int i=0;i<N;i++)A[i]=i+1;long long off=0;string out;
 while(Q--){int t;scanf("%d",&t);if(t==1){int p,x;scanf("%d %d",&p,&x);int idx=(int)((off+p-1)%N);A[idx]=x;}else if(t==2){int p;scanf("%d",&p);int idx=(int)((off+p-1)%N);out+=to_string(A[idx]);out+='\n';}else{long long k;scanf("%lld",&k);off=(off+k)%N;}}
 fputs(out.c_str(),stdout);return 0;}
