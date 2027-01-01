#include <bits/stdc++.h>
using namespace std;
const int N = 4000 + 10;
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
const int M = 100000 + 10;
typedef unsigned long long ull;
ull a[N][64], b[N][64];
vector<int> g[N];
int u[M], to[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &u[i], &to[i]);
        v[u[i]].push_back(to[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    int k = (n + 63) / 64;
    for (int i = 1; i <= n; ++i)
    {
        int x = id[i], p = (i - 1) / 64;
        a[x][p] |= 1ULL << ((i - 1) % 64);
        b[x][p] = a[x][p];
        for (int y : v[i])
        {
            if (id[y] != x)
                g[x].push_back(id[y]);
        }
    }
    for (int i = 1; i <= cnt; ++i)
    {
        for (int y : g[i])
        {
            for (int j = 0; j < k; ++j)
                a[i][j] |= a[y][j];
        }
    }
    for (int i = cnt; i >= 1; --i)
    {
        for (int y : g[i])
        {
            for (int j = 0; j < k; ++j)
                b[y][j] |= b[i][j];
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        int ans = 0, x = id[u[i]], y = id[to[i]];
        for (int j = 0; j < k; ++j)
            ans += __builtin_popcountll(a[x][j] & b[y][j]);
        printf("%d ", ans);
    }
}
