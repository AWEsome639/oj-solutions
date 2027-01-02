
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll N,X,Y;if(scanf("%lld %lld %lld",&N,&X,&Y)!=3)return 0;
ll d=llabs(X)+llabs(Y);
printf("%s\n",(d<=N&&(N-d)%2==0)?"Yes":"No");return 0;}
