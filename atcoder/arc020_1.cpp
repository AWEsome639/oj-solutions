#include <cstdio>
#include <cstdlib>
int main(){
    int a,b;
    if(scanf("%d %d",&a,&b)!=2) return 0;
    int da=abs(a), db=abs(b);
    if(da<db) printf("Ant\n");
    else if(db<da) printf("Bug\n");
    else printf("Draw\n");
    return 0;
}
