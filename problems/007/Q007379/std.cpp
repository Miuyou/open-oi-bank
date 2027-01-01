#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 20005, P = 998244353;
int n, c[N], d[N], to[N][2], dfn[N], low[N], stk[N], ins[N], id[N], pos[N];
int tim, top, tot;
vector<int> vec[N];
LL f[N], g[N], a[11][12];
LL pw(LL x, int k)
{
    LL r = 1;
    for (; k; k >>= 1, x = x * x % P)
        if (k & 1)
            r = r * x % P;
    return r;
}
void dfs(int u)
{
    dfn[u] = low[u] = ++tim;
    stk[++top] = u;
    ins[u] = 1;
    for (int j = 0; j < d[u]; ++j)
    {
        int v = to[u][j];
        if (!dfn[v])
        {
            dfs(v);
            low[u] = min(low[u], low[v]);
        }
        else if (ins[v])
            low[u] = min(low[u], dfn[v]);
    }
    if (low[u] == dfn[u])
    {
        ++tot;
        int v;
        do
        {
            v = stk[top--];
            ins[v] = 0;
            id[v] = tot;
            pos[v] = vec[tot].size();
            vec[tot].push_back(v);
        } while (v != u);
    }
}
void solve(int b, int type)
{
    int k = vec[b].size();
    memset(a, 0, sizeof(a));
    for (int i = 0; i < k; ++i)
    {
        int u = vec[b][i], z = max(1, 2 * d[u]);
        a[i][i] = z;
        LL v = c[u] % P;
        LL rhs = type ? (2 * v * f[u] % P - v * v % P + P) % P : v;
        a[i][k] = rhs * z % P;
        for (int j = 0; j < d[u]; ++j)
        {
            int v = to[u][j];
            if (id[v] == b)
                a[i][pos[v]] = (a[i][pos[v]] + P - 1) % P;
            else
                a[i][k] = (a[i][k] + (type ? g[v] : f[v])) % P;
        }
    }
    for (int i = 0; i < k; ++i)
    {
        int p = i;
        while (!a[p][i])
            ++p;
        for (int j = i; j <= k; ++j)
            swap(a[i][j], a[p][j]);
        LL v = pw(a[i][i], P - 2);
        for (int j = i; j <= k; ++j)
            a[i][j] = a[i][j] * v % P;
        for (int j = 0; j < k; ++j)
            if (j != i)
            {
                LL t = a[j][i];
                for (int h = i; h <= k; ++h)
                    a[j][h] = (a[j][h] - t * a[i][h] % P + P) % P;
            }
    }
    for (int i = 0; i < k; ++i)
    {
        int u = vec[b][i];
        if (type)
            g[u] = a[i][k];
        else
            f[u] = a[i][k];
    }
}
int main()
{
    cin >> n;
    for (int u = 1; u <= n; ++u)
    {
        cin >> c[u] >> d[u];
        for (int j = 0; j < d[u]; ++j)
        {
            cin >> to[u][j];
        }
    }
    for (int u = 1; u <= n; ++u)
        if (!dfn[u])
            dfs(u);
    for (int b = 1; b <= tot; ++b)
    {
        solve(b, 0);
        solve(b, 1);
    }
    cout << f[1] << ' ' << g[1] << '\n';
}
