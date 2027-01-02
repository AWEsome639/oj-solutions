#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<long long> D(N),V(N);
 for(int i=0;i<N;i++) cin>>D[i]>>V[i];
 long long h=0, ans=0;
 vector<int> stk;
 for(int i=0;i<N;i++){
   if(D[i]>h){ stk.push_back(i); }
   else{
     h+=D[i]; ans+=V[i];
     while(!stk.empty() && D[stk.back()]<=h){ int j=stk.back(); stk.pop_back(); h+=D[j]; ans+=V[j]; }
   }
 }
 while(!stk.empty() && D[stk.back()]<=h){ int j=stk.back(); stk.pop_back(); h+=D[j]; ans+=V[j]; }
 cout<<ans<<"\n"; return 0;}
