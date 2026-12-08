#include <cstdio>
#include <set>
using namespace std;
int main(){
    char buf[8];
    if(scanf("%s",buf)!=1)return 0;
    char owner=buf[0];
    int N; if(scanf("%d",&N)!=1)return 0;
    set<char> seen;
    seen.insert(owner);
    for(int i=0;i<N;i++){
        char z1,z2;
        if(scanf(" %c %c",&z1,&z2)!=2) return 0;
        if(z2==owner){ owner=z1; seen.insert(owner); }
    }
    printf("%c\n%d\n", owner, (int)seen.size());
    return 0;
}
