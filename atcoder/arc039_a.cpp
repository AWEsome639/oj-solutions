#include <cstdio>
#include <algorithm>
int main(){int A,B;if(scanf("%d %d",&A,&B)!=2)return 0;
int ans=-1000000000;
for(int pos=0;pos<3;pos++){int p=1;for(int i=0;i<pos;i++)p*=10;
 int cur=(A/p)%10, other=(B/p)%10;
 for(int d=0;d<=9;d++){
   if(pos==2&&d==0) continue;
   long long na=A+(long long)(d-cur)*p; long long nb=B+(long long)(d-other)*p;
   ans=std::max(ans,(int)(na-B)); ans=std::max(ans,(int)(A-nb));
 }}
printf("%d\n",ans);return 0;}
