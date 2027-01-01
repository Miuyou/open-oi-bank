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
int a[M], b[M], c[M], w[M], val[N][2], ans[N];
void take(int last)
{
    vector<int> nodes;
    while (true)
    {
        int i = st[top--], x = a[i], y = b[i];
        nodes.push_back(x);
        nodes.push_back(y);
        val[x][c[i]] = max(val[x][c[i]], w[i]);
        val[y][c[i]] = max(val[y][c[i]], w[i]);
        if (i == last)
            break;
    }
    for (int x : nodes)
    {
        if (val[x][0] && val[x][1])
            ans[x] = max(ans[x], val[x][0] + val[x][1]);
        val[x][0] = val[x][1] = 0;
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
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d%d", &a[i], &b[i], &c[i], &w[i]);
        v[a[i]].push_back({b[i], i});
        v[b[i]].push_back({a[i], i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
