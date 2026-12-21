#include <bits/stdc++.h>
using namespace std;
unordered_map<long long,long long> memo;
long long f(long long n){ if(n==0) return 0; if(n<12) return n; auto it=memo.find(n); if(it!=memo.end()) return it->second; long long r=max(n, f(n/2)+f(n/3)+f(n/4)); memo[n]=r; return r; }
int main(){long long n; while(scanf("%lld",&n)==1) printf("%lld\n", f(n)); return 0;}
