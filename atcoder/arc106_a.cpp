#include <cstdio>
int main(){long long N;scanf("%lld",&N);long long p3=3;for(int A=1;p3<=N&&A<=60;A++,p3*=3){long long rem=N-p3;if(rem<=0)continue;long long p5=5;for(int B=1;p5<=rem&&B<=40;B++,p5*=5){if(p5==rem){printf("%d %d\n",A,B);return 0;}}}printf("-1\n");return 0;}
