#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 vector<long long> T(N);
 for(int i=0;i<N;i++) cin>>T[i];
 sort(T.begin(),T.end());
 int ans=0; int i=0;
 while(i<N){ ans++; long long start=T[i]; int j=i; while(j<N && T[j]-start<=K) j++; i=j; }
 cout<<ans<<"\n"; return 0;}
