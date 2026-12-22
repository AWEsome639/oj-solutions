#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int> deg(N+1,0);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);deg[a]++;deg[b]++;}
 string out;out.reserve(N*12);
 for(int i=1;i<=N;i++){ll n=(ll)N-1-deg[i];ll c=(n>=3)?n*(n-1)*(n-2)/6:0;out+=to_string(c);out+=(i==N?'\n':' ');}
 fwrite(out.data(),1,out.size(),stdout);return 0;}
