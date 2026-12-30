#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
long long tr=1,fa=1,total=2;
for(int i=0;i<n;i++){char op[5];scanf("%s",op);
 long long ntr,nfa;
 if(op[0]=='A'){ntr=tr;nfa=tr+fa+fa;}else{ntr=tr+tr+fa;nfa=fa;}
 tr=ntr;fa=nfa;}
printf("%lld\n",tr);return 0;}
