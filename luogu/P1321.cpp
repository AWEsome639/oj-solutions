#include <cstdio>
#include <string>
using namespace std;
int main(){
    char buf[1005];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int n=s.size();
    int boy=0, girl=0;
    for(int i=0;i<n;i++){
        // 一个 boy 的起点：'b'，或 'o' 前面不是 b（说明 b 被覆盖），或 'y' 前面不是 o
        if(s[i]=='b') boy++;
        else if(s[i]=='o' && !(i>=1 && s[i-1]=='b')) boy++;
        else if(s[i]=='y' && !(i>=1 && s[i-1]=='o')) boy++;
        if(s[i]=='g') girl++;
        else if(s[i]=='i' && !(i>=1 && s[i-1]=='g')) girl++;
        else if(s[i]=='r' && !(i>=2 && s[i-2]=='g' && s[i-1]=='i')) girl++;
        else if(s[i]=='l' && !(i>=1 && s[i-1]=='r')) girl++;
    }
    printf("%d\n%d\n", boy, girl);
    return 0;
}
