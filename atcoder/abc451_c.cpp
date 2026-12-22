#include <bits/stdc++.h>
using namespace std;
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;multiset<long long> s;string out;out.reserve((size_t)Q*8);
 while(Q--){int t;long long h;scanf("%d %lld",&t,&h);if(t==1)s.insert(h);else{multiset<long long>::iterator it=s.begin();while(it!=s.end()&&*it<=h)it=s.erase(it);}out+=to_string(s.size());out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
