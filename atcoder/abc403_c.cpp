#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,Q;scanf("%d %d %d",&N,&M,&Q);vector<char> all(N+1,0);unordered_set<long long> st;st.reserve(1<<20);st.max_load_factor(0.7);string out;
 while(Q--){int t,x;scanf("%d %d",&t,&x);if(t==1){int y;scanf("%d",&y);st.insert((long long)x*(M+1)+y);}else if(t==2){all[x]=1;}else{int y;scanf("%d",&y);bool ok=all[x]||st.count((long long)x*(M+1)+y);out+=ok?"Yes\n":"No\n";}}
 fputs(out.c_str(),stdout);return 0;}
