#include <cstdio>
int main(){long long H,W;int N;scanf("%lld %lld %d",&H,&W,&N);int cnt[26]={0};for(int i=0;i<N;i++){int a;scanf("%d",&a);cnt[a]++;}long long used=0;for(int k=25;k>=0;k--){if(k<25)used*=4;long long cells=(H>>k)*(W>>k);if(used+cnt[k]>cells){printf("No\n");return 0;}used+=cnt[k];}printf("Yes\n");return 0;}
