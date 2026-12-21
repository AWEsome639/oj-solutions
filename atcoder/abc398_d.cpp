#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long R,C; char s[200005]; scanf("%d %lld %lld",&N,&R,&C); scanf("%s",s);
 unordered_set<long long> st; st.reserve(1<<20); st.max_load_factor(0.7);
 auto key=[&](long long r,long long c){ return (r+400000LL)*2000003LL + (c+400000LL); };
 long long pr=0,pc=0; st.insert(key(0,0));
 string out; out.reserve(N);
 for(int t=0;t<N;t++){ char ch=s[t]; if(ch=='N')pr--; else if(ch=='S')pr++; else if(ch=='W')pc--; else pc++; out += st.count(key(pr-R,pc-C)) ? '1' : '0'; st.insert(key(pr,pc)); }
 printf("%s\n",out.c_str()); return 0; }
