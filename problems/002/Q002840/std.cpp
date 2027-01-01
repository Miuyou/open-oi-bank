#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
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
int a[N], best[N];
vector<int> g[N];
void update(int x, int y)
{
    int z = best[x];
    if (!z || a[y] > a[z] || (a[y] == a[z] && y < z))
        best[x] = y;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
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
        update(id[i], i);
        for (int y : v[i])
        {
            if (id[i] != id[y])
                g[id[i]].push_back(id[y]);
        }
    }
    for (int i = 1; i <= cnt; ++i)
    {
        for (int y : g[i])
            update(i, best[y]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", best[id[i]], i == n ? '\n' : ' ');
}
