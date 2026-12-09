#include <bits/stdc++.h>
using namespace std;
struct node{
    long long to,val;
    bool operator >(const node &other)const{
        return val>other.val;
    }
};
struct f{
    long long u,w;
};
vector <f> e[100007],de[100007];
int n,m,x;
long long dis[100007],vis[100007],ans[100007];
void dijkstra(int st){
    priority_queue<node,vector<node>,greater<node> >q;
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    dis[st]=0;
    q.push({st,0});
    while(q.size()){
        int u=q.top().to;
        q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:e[u]){
            if(dis[it.u]>=dis[u]+it.w){
                dis[it.u]=dis[u]+it.w;
                q.push({it.u,dis[it.u]});
            }
        }
    }
}
void dijkstra_(int st){
    priority_queue<node,vector<node>,greater<node> >q;
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    dis[st]=0;
    q.push({st,0});
    while(q.size()){
        int u=q.top().to;
        q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:de[u]){
            if(dis[it.u]>=dis[u]+it.w){
                dis[it.u]=dis[u]+it.w;
                q.push({it.u,dis[it.u]});
            }
        }
    }
}
int main(){
    cin >> n >> m >> x;
    for(int i=1;i<=m;i++){
        long long u,v,w;
        cin >> u >> v >> w;
        e[u].push_back({v,w});
        de[v].push_back({u,w});
    }
    dijkstra(x);
    for(int i=1;i<=n;i++){
        ans[i]=dis[i];
    }
    dijkstra_(x);
    long long sum=-1;
    for(int i=1;i<=n;i++){
        ans[i]+=dis[i];
        sum=max(ans[i],sum);
    }
    cout << sum;
}