#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tim;
int st[M], top;
int a[M], b[M], mx, mark[N];
vector<int> g[N];
void link_node(int x)
{
    if (mark[x] == mx)
        return;
    mark[x] = mx;
    g[x].push_back(mx);
    g[mx].push_back(x);
}
void take(int last)
{
    mx++;
    while (true)
    {
        int i = st[top--];
        link_node(a[i]);
        link_node(b[i]);
        if (i == last)
            break;
    }
}
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        int y = e.y;
        if (e.id == pre)
            continue;
        if (!dfn[y])
        {
            st[++top] = e.id;
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
                take(e.id);
        }
        else if (dfn[y] < dfn[x])
        {
            st[++top] = e.id;
            low[x] = min(low[x], dfn[y]);
        }
    }
}
int n, m, sz[N];
long long ans;
void calc(int x, int fa)
{
    sz[x] = (x <= n);
    long long sum = 0;
    for (int y : g[x])
    {
        if (y == fa)
            continue;
        calc(y, x);
        sz[x] += sz[y];
        sum += 1LL * sz[y] * (n - sz[y]);
    }
    if (x > n)
    {
        sum += 1LL * sz[x] * (n - sz[x]);
        ans += sum * ((int)g[x].size() - 1);
    }
}
int main()
{
    cin >> n >> m;
    mx = n;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &a[i], &b[i]);
        v[a[i]].push_back({b[i], i});
        v[b[i]].push_back({a[i], i});
    }
    dfs(1, 0);
    calc(1, 0);
    cout << ans - 1LL * n * (n - 1);
}
