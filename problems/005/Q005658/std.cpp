#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], dfn[N], low[N], st[N], top, tot, c[N], cnt;
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!c[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (low[x] != dfn[x])
        return;
    ++cnt;
    while (1)
    {
        int y = st[top--];
        c[y] = cnt;
        if (y == x)
            break;
    }
}
void read()
{
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i);
}

vector<int> g[N];
long long sum[N], f[N];
int main()
{
    int s, t;
    cin >> n >> m >> s >> t;
    read();
    for (int x = 1; x <= n; ++x)
    {
        sum[c[x]] += a[x];
        for (int y : v[x])
            if (c[x] != c[y])
                g[c[x]].push_back(c[y]);
    }
    fill(f + 1, f + cnt + 1, -1);
    f[c[s]] = sum[c[s]];
    for (int i = cnt; i >= 1; --i)
        if (f[i] >= 0)
            for (int y : g[i])
                f[y] = max(f[y], f[i] + sum[y]);
    cout << f[c[t]];
}
