#include <stdio.h>
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int n;if(scanf("%d",&n)!=1)break;if(n<=0){puts("");continue;}if(n==1){puts("#");}else{for(int i=0;i<n;i++){if(i==0||i==n-1){for(int j=0;j<n;j++)putchar('#');}else{putchar('#');for(int j=1;j<n-1;j++)putchar('.');putchar('#');}putchar('\n');}}putchar('\n');}return 0;}
