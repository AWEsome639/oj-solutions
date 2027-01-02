#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int T; long long X,Y; if(!(cin>>T>>X>>Y)) return 0;
 string A,B; cin>>A>>B;
 long long a=X,b=Y, ans=0;
 for(int i=0;i<T;i++){
   if(A[i]=='L') a--; else if(A[i]=='R') a++;
   if(B[i]=='L') b--; else if(B[i]=='R') b++;
   if(a==b) ans++;
 }
 cout<<ans<<"\n"; return 0;}
