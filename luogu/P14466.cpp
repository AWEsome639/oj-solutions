#include <cstdio>
#include <string>
#include <vector>
using namespace std;
int n,m,k;
vector<string> lastWord;   // 每句的最后一个单词
bool rhyme(int a,int b){
    const string &x=lastWord[a], &y=lastWord[b];
    if((int)x.size()<k || (int)y.size()<k) return false;
    return x.compare(x.size()-k,k,y,y.size()-k,k)==0;
}
int main(){
    if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
    lastWord.assign(n,"");
    char buf[100005];
    for(int i=0;i<n;i++){
        string w;
        for(int j=0;j<m;j++){ if(scanf("%s",buf)!=1) return 0; w=buf; }
        lastWord[i]=w;
    }
    long long aabb=0,abab=0,abba=0;
    int stanzas=n/4;
    for(int s=0;s<stanzas;s++){
        int a=s*4, b=a+1, c=a+2, d=a+3;
        if(rhyme(a,b)&&rhyme(c,d)) aabb++;
        if(rhyme(a,c)&&rhyme(b,d)) abab++;
        if(rhyme(a,d)&&rhyme(b,c)) abba++;
    }
    printf("%lld %lld %lld\n",aabb,abab,abba);
    return 0;
}
