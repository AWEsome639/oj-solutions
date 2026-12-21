#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<vector<int>> ing(N+1);vector<int> rem(M);
 for(int i=0;i<M;i++){int k;scanf("%d",&k);rem[i]=k;for(int j=0;j<k;j++){int a;scanf("%d",&a);ing[a].push_back(i);}}
 vector<int> B(N);for(int i=0;i<N;i++)scanf("%d",&B[i]);
 int done=0;string out;out.reserve(N*8);
 for(int i=0;i<N;i++){int b=B[i];for(int d:ing[b]){if(--rem[d]==0)done++;}out+=to_string(done);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
