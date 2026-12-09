#include <bits/stdc++.h>
using namespace std;
int low[500007],dfn[500007],cnt,tot,st[500007],top;
vector <int> e[500007],ans[500007];
void tarjan(int nx,int root,int fa){
    dfn[nx]=low[nx]=++tot;
    st[++top]=nx;
    int flag=0;
    for(auto it:e[nx]){
        if(it==fa) continue;
        if(!dfn[it]){
            flag++;
            tarjan(it,root,nx);
            low[nx]=min(low[nx],low[it]);
            if(low[it]>=dfn[nx]){
                cnt++;
                int x;
                do{
                    x=st[top--];
                    ans[cnt].push_back(x);
                }while(x!=it);
                ans[cnt].push_back(nx);
            }
        }else{
            low[nx]=min(low[nx],dfn[it]);
        }
    }
    if(fa==0&&flag==0){
        ans[++cnt].push_back(nx);
        return;
    }
}
int read(){
    char ch=getchar();
    int ret=0;
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)){
        ret=ret*10+ch-'0';
        ch=getchar();
    }
    return ret;
}
void write(int x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>=10){
        write(x/10);
    }
    putchar(x%10+'0');
    return ;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n=read();
    int m=read();
    for(int i=1;i<=m;i++){
        int u=read();
        int v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            //memset(st,0,sizeof(st));
            top=0;
            tarjan(i,i,0);
        }
    }
    write(cnt);
    putchar('\n');
    for(int i=1;i<=cnt;i++){
        write(ans[i].size());
        putchar(' ');
        for(auto it:ans[i]){
            write(it);
            putchar(' ');
        }
        putchar('\n');
    }
}