#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long sum=0, mxR=-1;
 for(int i=0;i<N;i++){ long long t,r; cin>>t>>r; sum += t+r; if(r>mxR) mxR=r; }
 cout<<sum-mxR<<"\n"; return 0;}
