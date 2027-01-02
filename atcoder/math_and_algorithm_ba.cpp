
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
printf("%s\n",((N&(N+1))==0)?"Second":"First");return 0;}
