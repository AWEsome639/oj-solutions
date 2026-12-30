#include <cstdio>
int cnt[10];
double score(int c[10]){double s=0;for(int i=1;i<=9;i++){double t=i;for(int k=0;k<c[i];k++)t*=10;s+=t;}return s;}
int main(){int K;scanf("%d",&K);char S[10],T[10];scanf("%s %s",S,T);int cs[10]={0},ct[10]={0};for(int i=0;i<4;i++){cs[S[i]-'0']++;ct[T[i]-'0']++;}for(int i=1;i<=9;i++)cnt[i]=K-cs[i]-ct[i];long long win=0,tot=0;for(int i=1;i<=9;i++)for(int j=1;j<=9;j++){long long w;if(i==j)w=(long long)cnt[i]*(cnt[i]-1);else w=(long long)cnt[i]*cnt[j];if(w<=0)continue;cs[i]++;ct[j]++;double x=score(cs),y=score(ct);cs[i]--;ct[j]--;tot+=w;if(x>y)win+=w;}printf("%.12f\n",(double)win/(double)tot);return 0;}
