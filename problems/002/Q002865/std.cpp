#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
int sz[N], seen[N];
vector<int> in[N], g[N];
void mark(int x, int col)
{
    seen[x] = col;
    for (int y : g[x])
    {
        if (seen[y] != col)
            mark(y, col);
    }
}
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        sz[id[i]]++;
        for (int y : v[i])
        {
            if (id[i] != id[y])
                in[id[y]].push_back(id[i]);
        }
    }
    for (int i = cnt; i >= 1; --i)
    {
        if (sz[i] > 1)
            ans += sz[i];
        for (int x : in[i])
            g[x].push_back(i);
    }
    for (int i = 1; i <= cnt; ++i)
    {
        for (int y : g[i])
        {
            if (seen[y] == i)
                continue;
            ans++;
            mark(y, i);
        }
    }
    cout << ans;
}
