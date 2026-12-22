#include <bits/stdc++.h>
using namespace std;
int main(){const int N=100000;vector<char> win(N+1,0);for(int n=1;n<=N;n++){for(int k=1;k*k<=n;k++){if(!win[n-k*k]){win[n]=1;break;}}}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*8);while(T--){int n;if(scanf("%d",&n)!=1)break;out+=(win[n]?"Aayush\n":"Akash\n");}fwrite(out.data(),1,out.size(),stdout);return 0;}
