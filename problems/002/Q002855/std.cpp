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
const int M = 300000 + 10;
int a[N], u[M], to[M], w[M];
long long sum[N], f[N], g[N];
vector<int> out[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &u[i], &to[i], &w[i]);
        v[u[i]].push_back(to[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        sum[id[i]] += a[i];
        for (int y : v[i])
        {
            if (id[i] != id[y])
                out[id[i]].push_back(id[y]);
        }
    }
    int s = id[1];
    fill(f + 1, f + cnt + 1, -1);
    fill(g + 1, g + cnt + 1, -1);
    f[s] = g[s] = sum[s];
    for (int i = cnt; i >= 1; --i)
    {
        if (f[i] == -1)
            continue;
        for (int y : out[i])
            f[y] = max(f[y], f[i] + sum[y]);
    }
    for (int i = 1; i <= cnt; ++i)
    {
        for (int y : out[i])
        {
            if (g[y] != -1)
                g[i] = max(g[i], g[y] + sum[i]);
        }
    }
    long long ans = sum[s];
    for (int i = 1; i <= m; ++i)
    {
        int x = id[u[i]], y = id[to[i]];
        if (x == y || f[y] == -1 || g[x] == -1)
            continue;
        ans = max(ans, f[y] + g[x] - sum[s] - w[i]);
    }
    cout << ans;
}
