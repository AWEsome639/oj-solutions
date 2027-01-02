#include <bits/stdc++.h>
using namespace std;
int main(){long long X,Y;if(scanf("%lld %lld",&X,&Y)!=2)return 0;
vector<pair<long long,long long>>seq;long long x=X,y=Y;
while(!(x==1&&y==1)){seq.push_back({x,y});if(x>y)x-=y;else if(y>x)y-=x;else break;}
printf("%d\n",(int)seq.size());
for(int i=(int)seq.size()-1;i>=0;i--)printf("%lld %lld\n",seq[i].first,seq[i].second);
return 0;}
