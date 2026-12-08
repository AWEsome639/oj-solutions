#include <cstdio>
#include <algorithm>
typedef long long ll;
static bool leap(int y){return (y%4==0&&y%100!=0)||(y%400==0);}
static ll minutesOf(int y,int mo,int d,int h,int mi){
 ll days=0;
 for(int t=0;t<y;t++)days+=leap(t)?366:365;
 int md[12]={31,28,31,30,31,30,31,31,30,31,30,31};
 for(int t=0;t<mo-1;t++)days+=md[t];
 if(mo>2&&leap(y))days+=1;
 days+=d-1;
 return (days*24+h)*60+mi;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;static int t[5005];for(int i=0;i<n;i++)scanf("%d",&t[i]);
int y1,mo1,d1,h1,mi1,y2,mo2,d2,h2,mi2;
if(scanf("%d-%d-%d-%d:%d",&y1,&mo1,&d1,&h1,&mi1)!=5)return 0;
if(scanf("%d-%d-%d-%d:%d",&y2,&mo2,&d2,&h2,&mi2)!=5)return 0;
ll total=minutesOf(y2,mo2,d2,h2,mi2)-minutesOf(y1,mo1,d1,h1,mi1);
std::sort(t,t+n);int cnt=0;
for(int i=0;i<n;i++){if(t[i]<=total){total-=t[i];cnt++;}else break;}
printf("%d\n",cnt);return 0;}
