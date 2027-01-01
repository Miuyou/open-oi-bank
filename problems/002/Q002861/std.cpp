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
int a[M], b[M], c[N];
bool ans[N];
vector<int> g[N];
void take(int last)
{
    vector<int> nodes;
    while (true)
    {
        int i = st[top--], x = a[i], y = b[i];
        if (g[x].empty())
            nodes.push_back(x);
        if (g[y].empty())
            nodes.push_back(y);
        g[x].push_back(y);
        g[y].push_back(x);
        if (i == last)
            break;
    }
    bool ok = true;
    queue<int> q;
    q.push(nodes[0]);
    c[nodes[0]] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
        {
            if (!c[y])
            {
                c[y] = 3 - c[x];
                q.push(y);
            }
            else if (c[x] == c[y])
                ok = false;
        }
    }
    for (int x : nodes)
    {
        if (!ok)
            ans[x] = true;
        c[x] = 0;
        g[x].clear();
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
        scanf("%d%d", &a[i], &b[i]);
        v[a[i]].push_back({b[i], i});
        v[b[i]].push_back({a[i], i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
        putchar(ans[i] ? '1' : '0');
    puts("");
}
