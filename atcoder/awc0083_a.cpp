#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long D; if(!(cin>>N>>D)) return 0;
 __int128 sumA=0, sumB=0;
 for(int i=0;i<N;i++){ long long a,b; cin>>a>>b; sumA+=a; sumB+=b; }
 __int128 ans = sumA + (__int128)D*sumB;
 string s; __int128 x=ans;
 if(x==0) s="0";
 while(x>0){ s.push_back(char('0'+(int)(x%10))); x/=10; }
 reverse(s.begin(),s.end());
 cout<<s<<"\n"; return 0;}
