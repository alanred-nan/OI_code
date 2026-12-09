#include <bits/stdc++.h>
using namespace std;
int n,m,vis[1000007],dis[1000007],ans[1000007],mod=100003;
vector<int> e[1000007];
struct f{
    int to,val;
    bool operator >(const f &other)const{
        return val>other.val;
    }
};
void dijkstra(){
    priority_queue<f,vector<f>,greater<f> >q;
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    dis[1]=0;
    ans[1]=1;
    q.push({1,0});
    while(q.size()){
        int u=q.top().to;
        q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:e[u]){
            if(dis[it]==dis[u]+1){
                ans[it]=(ans[it]+ans[u])%mod;
            }
            if(dis[it]>dis[u]+1){
                dis[it]=dis[u]+1;
                ans[it]=ans[u];
                q.push({it,dis[it]});
            }
        }
    }
}
int main(){
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dijkstra();
    for(int i=1;i<=n;i++){
        cout << ans[i] << "\n";
    }
}
