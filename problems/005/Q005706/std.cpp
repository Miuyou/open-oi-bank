#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, tot, cnt, top, dfn[N], low[N], st[N], col[N];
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
        else if (!col[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x])
    {
        ++cnt;
        while (1)
        {
            int y = st[top--];
            col[y] = cnt;
            if (y == x)
                break;
        }
    }
}

const int M = 300010;
int m, x[M], y[M], w[M];
vector<int> g[N];
long long d[N];
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &x[i], &y[i], &w[i]);
        v[x[i]].push_back(y[i]);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i);
    for (int i = 1; i <= m; ++i)
    {
        int a = col[x[i]], b = col[y[i]];
        if (a == b && w[i])
        {
            cout << -1;
            return 0;
        }
        if (a != b)
            g[a].push_back(i);
    }
    fill(d + 1, d + cnt + 1, 1);
    for (int i = cnt; i; --i)
        for (int j : g[i])
        {
            int b = col[y[j]];
            d[b] = max(d[b], d[i] + w[j]);
        }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += d[col[i]];
    cout << ans;
}
