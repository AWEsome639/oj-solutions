#include <cstdio>
#include <cstring>
int main(){int n;scanf("%d",&n);long long sum=0;int x=0,y=0,z=0;char s[15];for(int i=0;i<n;i++){scanf("%s",s);int L=(int)strlen(s);for(int j=0;j+1<L;j++)if(s[j]=='A'&&s[j+1]=='B')sum++;int st=(s[0]=='B'),en=(s[L-1]=='A');if(st&&en)x++;else if(st)y++;else if(en)z++;}if(x>0){sum+=x-1;if(y>0){sum++;y--;}if(z>0){sum++;z--;}long long p=(y<z?y:z);sum+=p;}else{long long p=(y<z?y:z);sum+=p;}printf("%lld\n",sum);return 0;}
