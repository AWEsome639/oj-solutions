#include <cstdio>
int main(){long long A,B,C;scanf("%lld %lld %lld",&A,&B,&C);long long cnt=0;while(1){if(A%2||B%2||C%2){printf("%lld\n",cnt);return 0;}if(A==B&&B==C){printf("-1\n");return 0;}long long na=B/2+C/2,nb=A/2+C/2,nc=A/2+B/2;A=na;B=nb;C=nc;cnt++;}return 0;}
