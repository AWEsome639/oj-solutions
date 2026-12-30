#include <cstdio>
int main(){
    int e[6], b, l[6];
    for(int i=0;i<6;i++) if(scanf("%d",&e[i])!=1) return 0;
    if(scanf("%d",&b)!=1) return 0;
    for(int i=0;i<6;i++) if(scanf("%d",&l[i])!=1) return 0;
    int c=0;
    for(int i=0;i<6;i++) for(int j=0;j<6;j++) if(l[i]==e[j]) c++;
    int bonus=0;
    for(int i=0;i<6;i++) if(l[i]==b) bonus=1;
    int ans;
    if(c==6) ans=1;
    else if(c==5&&bonus) ans=2;
    else if(c==5) ans=3;
    else if(c==4) ans=4;
    else if(c==3) ans=5;
    else ans=0;
    printf("%d\n",ans);
    return 0;
}
