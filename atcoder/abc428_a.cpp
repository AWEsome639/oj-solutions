#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll S,A,B,X;cin>>S>>A>>B>>X;ll cyc=A+B;ll full=X/cyc,rem=X%cyc;cout<<full*A*S+min(rem,A)*S<<"\n";return 0;}
