#include <cstdio>
#include <string>
#include <vector>
using namespace std;
int main(){
    char buf[64];
    if(scanf("%s",buf)!=1) return 0;
    string s=buf; int n=(int)s.size();
    vector<int> v(n); int S=0;
    for(int i=0;i<n;i++){ v[i]=s[i]-'a'+1; S+=v[i]; }
    /* 1) swap-based: transfer 1 between a pair */
    for(int i=0;i<n;i++) for(int j=0;j<n;j++){
        if(i==j) continue;
        for(int d=-1; d<=1; d+=2){
            int a=v[i]+d, b=v[j]-d;
            if(a<1||a>26||b<1||b>26) continue;
            string t=s; t[i]=(char)('a'+a-1); t[j]=(char)('a'+b-1);
            if(t!=s && (int)t.size()<=20){ printf("%s\n",t.c_str()); return 0; }
        }
    }
    /* 2) split one letter into two */
    if(n+1<=20){
        for(int i=0;i<n;i++) if(v[i]>=2){
            for(int a=1;a<v[i];a++){
                int b=v[i]-a;
                if(a<1||a>26||b<1||b>26) continue;
                string t=s.substr(0,i); t+=(char)('a'+a-1); t+=(char)('a'+b-1); t+=s.substr(i+1);
                printf("%s\n",t.c_str()); return 0;
            }
        }
    }
    /* 3) merge two letters into one */
    if(n-1>=1){
        for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){
            int sum=v[i]+v[j];
            if(sum<1||sum>26) continue;
            string t=s.substr(0,i)+s.substr(i+1,j-i-1)+s.substr(j+1);
            t.insert(t.begin()+i,(char)('a'+sum-1));
            if((int)t.size()>=1 && t!=s){ printf("%s\n",t.c_str()); return 0; }
        }
    }
    printf("NO\n");
    return 0;
}
