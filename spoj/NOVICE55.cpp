#include <bits/stdc++.h>
using namespace std;
int main(){const int N=10000;vector<int> g(N+1,0);vector<char> seen(1024,0);
 for(int n=2;n<=N;n++){fill(seen.begin(),seen.end(),0);for(int i=0;i<=n-2;i++){int v=g[i]^g[n-2-i];if(v<(int)seen.size())seen[v]=1;}int m=0;while(m<(int)seen.size()&&seen[m])m++;g[n]=m;}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*8);while(T--){int n;if(scanf("%d",&n)!=1)break;out+= (g[n]?"Aayush\n":"Akash\n");}fwrite(out.data(),1,out.size(),stdout);return 0;}
