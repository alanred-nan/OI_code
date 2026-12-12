#include <bits/stdc++.h>
using namespace std;
vector <int> e[10007];
vector <int> seq,ret;
queue <int> q;
int del_e1,del_e2;
int deg[10007],vis[10007],ntin_cy[10007];
int cur,pre;
void dfs(int nx){
    seq.push_back(nx);
    vis[nx]=1;
    for(auto it:e[nx]){
        if((nx==del_e1&&it==del_e2)||(nx==del_e2&&it==del_e1)) continue;//不走删边
        if(vis[it]) continue;
        dfs(it);
    }
}
int main(){
    int n,m;
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        sort(e[i].begin(),e[i].end());
        deg[i]=e[i].size();
        if(deg[i]==1) q.push(i);//判环
    }
    ret.clear();
    if(n-1==m){
        memset(vis,0,sizeof(vis));
        seq.clear();
        dfs(1);//从字典序最小的1开始
        ret=seq;
    }else{
        while(q.size()){//找环
            int u=q.front();
            q.pop();
            ntin_cy[u]=1;
            for(auto it:e[u]){
                if(!ntin_cy[it]&&--deg[it]==1){
                    q.push(it);
                }
            }
        }
        vector<int> cyc;
        cyc.push_back(-1);
        int st=-1;//字典序最小的环的起点
        for(int i=1;i<=n;i++){
            if(!ntin_cy[i]){
                st=i;
                break;
            }
        }
        int nx=st,pre=-1;
        while(1){
            cyc.push_back(nx);
            int nxt=-1;
            for(int it:e[nx]){
                if(!ntin_cy[it]&&it!=pre){//遍历环
                    nxt=it;
                    break;
                }
            }
            if(nxt==-1)break;//边界
            pre=nx;//gggg
            nx=nxt;//手动维护pre->nx->nxt
            if(nx==st)break;//遍历完毕
        }
        int cz=cyc.size();
        seq.clear();
        for(int i=1;i<=cz;i++) {//断环
            del_e1=cyc[i];
            del_e2=cyc[i==cz?1:i+1];
            memset(vis,0,sizeof(vis));
            seq.clear();
            dfs(1);
            if(ret.empty()||seq<ret)ret=seq;
        }
    }
    for (int i=0;i<n;i++) {
        if(i)cout << ' ';
        cout << ret[i];
    }
}