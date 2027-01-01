#include <bits/stdc++.h>
using namespace std;
const int N = 12010;
int n, m, dfn[N], low[N], st[N], top, tot, c[N], cnt;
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

unsigned long long b[N][190];
vector<int> g[N];
int ans[N];
int main()
{
    cin >> n >> m;
    read();
    for (int x = 1; x <= n; ++x)
    {
        b[c[x]][(x - 1) / 64] |= 1ULL << ((x - 1) % 64);
        for (int y : v[x])
            if (c[x] != c[y])
                g[c[x]].push_back(c[y]);
    }
    int k = (n + 63) / 64;
    for (int i = 1; i <= cnt; ++i)
    {
        for (int y : g[i])
            for (int j = 0; j < k; ++j)
                b[i][j] |= b[y][j];
        for (int j = 0; j < k; ++j)
            ans[i] += __builtin_popcountll(b[i][j]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[c[i]] - 1);
}
