#include <bits/stdc++.h>
using namespace std;
int n,m,k;
long long c[100007];
int fa[100007],tim[100007],nowtime=0;
struct edge{
    int u,v,belong;
    long long w;
    edge(int uu,int vv,long long ww,int belongg=-1){
        u=uu,v=vv,w=ww,belong=belongg;
    }
    bool operator <(const edge& other)const{
        return w<other.w;
    }
};
vector <edge> e;
vector <edge> modified;
int find(int x){
    if(tim[x]!=nowtime){
        fa[x]=x;
        tim[x]=nowtime;
    }
    int root=x;
    while(fa[root] != root) root = fa[root];
    while(fa[x] != root){
        int tmp=fa[x];
        fa[x]=root;
        x=tmp;
    }
    return root;
}
bool unite(int x,int y){
    if(find(x)==find(y)){
        return 0;
    }else{
        fa[find(y)]=find(x);
        return 1;
    }
}
void kruskal(){
    int tot=0;
    for(auto it:e){
        if(unite(it.u,it.v)){
            modified.emplace_back(it.u,it.v,it.w,-1);
            tot++;
            if(tot==n-1) return;
        }
    }
}
long long kruskal2(int mask){
    nowtime++;
    long long sum=0;
    for(int i=1;i<=k;i++){
        if(mask&(1<<(i-1))) sum+=c[i];
    }
    int tot=n;
    for(auto it:modified){
        if(it.belong!=-1){//is_valid
            int j=it.belong;
            if(!(mask&(1<<(j-1))))continue;
        }
        if(find(it.u)!=find(it.v)){
            unite(it.u,it.v);
            sum+=it.w;
        }
    }
    return sum;
}
long long read(){
    long long x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9')
    {
        if(ch == '-') f = -1;
        ch = getchar();
    }
    while(ch >= '0' && ch <= '9')
    {
        x =x*10+ch-'0';
        ch = getchar();
    }
    return x * f;
}

int main(){
    //freopen("road.in","r",stdin);
    //freopen("road.out","w",stdout);

    n=read();
    m=read();
    k=read();
    for(int i=1;i<=m;i++){
        long long x,y,z;
        x=read();
        y=read();
        z=read();
        e.emplace_back(x,y,z);
    }
    sort(e.begin(),e.end());
    nowtime++;
    kruskal();
    for(int i=1;i<=k;i++){
        c[i]=read();
        for(int j=1;j<=n;j++){
            long long a=read();
            int hhh=n+i;
            modified.emplace_back(hhh,j,a,i/*第j号城镇*/);/*virtual edge*/
        }
    }
    sort(modified.begin(),modified.end());
    long long ans=1e12+7;
    for(int i=0;i<(1<<k);i++){
        ans=min(ans,kruskal2(i));
    }
    cout << ans;
}