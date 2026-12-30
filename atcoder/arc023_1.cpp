#include <cstdio>
int md[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
long long cnt(int y,int m,int d){long long t=0;for(int i=1;i<y;i++){t+=((i%4==0&&i%100!=0)||i%400==0)?366:365;}for(int i=1;i<m;i++){t+=md[i];if(i==2&&((y%4==0&&y%100!=0)||y%400==0))t++;}t+=d-1;return t;}
int main(){int y,m,d;scanf("%d %d %d",&y,&m,&d);printf("%lld\n",735369-cnt(y,m,d));return 0;}
