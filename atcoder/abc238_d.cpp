#include <cstdio>
int main(){int T;scanf("%d",&T);while(T--){unsigned long long a,s;scanf("%llu %llu",&a,&s);
 if(s<2*a){puts("No");continue;}
 unsigned long long c=s-2*a;puts((c&a)?"No":"Yes");}return 0;}
