#include <bits/stdc++.h>
using namespace std;
int main(){string S;if(!(cin>>S))return 0;long long ca=0,cab=0,ans=0;
 for(size_t i=0;i<S.size();i++){char c=S[i];if(c=='A')ca++;else if(c=='B'){if(ca>0){ca--;cab++;}}else{if(cab>0){cab--;ans++;}}}
 printf("%lld\n",ans);return 0;}
