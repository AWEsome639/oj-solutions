#include <cstdio>
#include <string>
#include <queue>
#include <unordered_map>
using namespace std;
int main(){
    char buf[16];
    if(scanf("%s",buf)!=1)return 0;
    string start=buf;
    string target="123804765";
    if(start==target){ printf("0\n"); return 0; }
    unordered_map<string,int> d;
    d.reserve(400000);
    queue<string> q;
    d[target]=0; q.push(target);
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    while(!q.empty()){
        string cur=q.front(); q.pop();
        int dist=d[cur];
        if(cur==start){ printf("%d\n", dist); return 0; }
        int pos=cur.find('0');
        int x=pos/3, y=pos%3;
        for(int k=0;k<4;k++){
            int nx=x+dx[k], ny=y+dy[k];
            if(nx<0||ny<0||nx>2||ny>2) continue;
            string nxt=cur;
            swap(nxt[pos], nxt[nx*3+ny]);
            if(!d.count(nxt)){ d[nxt]=dist+1; q.push(nxt); }
        }
    }
    return 0;
}
