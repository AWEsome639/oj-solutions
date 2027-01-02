#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long D,K,C; if(!(cin>>N>>D>>K>>C)) return 0;
 vector<long long> e(N);
 for(int i=0;i<N;i++){ long long a,b; cin>>a>>b; e[i] = (b==1)? max(a-C,0LL) : a; }
 sort(e.rbegin(),e.rend());
 long long sum=0, best=-1;
 for(int m=1;m<=N;m++){ sum += e[m-1]; long long val = sum - (long long)(m-1)*K; if(val>best) best=val; }
 if(best>=D) cout<<best<<"\n"; else cout<<-1<<"\n";
 return 0;}
