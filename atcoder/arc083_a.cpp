#include <bits/stdc++.h>
using namespace std;
int main(){long long A,B,C,D,E,F;if(!(cin>>A>>B>>C>>D>>E>>F))return 0;
vector<char> ok((size_t)F+1,0);ok[0]=1;
for(long long s=0;s<=F;s++){if(!ok[s])continue;if(s+C<=F)ok[s+C]=1;if(s+D<=F)ok[s+D]=1;}
long long bw=100*A,bs=0;
for(long long a=0;a*100*A<=F;a++)for(long long b=0;a*100*A+b*100*B<=F;b++){
  long long water=a*100*A+b*100*B;if(water==0)continue;
  long long maxs=min(F-water,water*E/100);if(maxs<0)continue;
  for(long long s=maxs;s>=0;s--){if(!ok[s])continue;
    bool better=false;long long lhs=s*(bw+bs),rhs=bs*(water+s);
    if(lhs>rhs)better=true;else if(lhs==rhs&&(water+s)<(bw+bs))better=true;
    if(better){bw=water;bs=s;}break;}
}
cout<<bw+bs<<" "<<bs<<endl;}
