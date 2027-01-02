#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long best=-1; int bi=-1;
 for(int i=1;i<=N;i++){ long long a,b; cin>>a>>b; if(a+b>best){ best=a+b; bi=i; } }
 cout<<bi<<"\n"; return 0;}
