#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int f[60][N], deg[N], que[N], h[N], id[N], pos[N], len[N];
int jump(int x, long long k)
{
    for (int j = 0; k; ++j, k >>= 1)
        if (k & 1)
            x = f[j][x];
    return x;
}
int dist(int x, int y)
{
    if (h[y])
    {
        int d = h[x] - h[y];
        if (d < 0 || jump(x, d) != y)
            return -1;
        return d;
    }
    int u = jump(x, h[x]);
    if (id[u] != id[y])
        return -1;
    int c = len[id[y]];
    return h[x] + (pos[y] - pos[u] + c) % c;
}
int solve(int s, long long k, int u, int v)
{
    int a = dist(s, u);
    if (a < 0 || a >= k)
        return jump(s, k);
    k -= a;
    int b = dist(v, u);
    if (b >= 0)
        k %= b + 1;
    if (!k)
        return u;
    return jump(v, k - 1);
}
int main()
{
    int n, q, l = 0, r = 0, cnt = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &f[0][i]);
        deg[f[0][i]]++;
    }
    for (int j = 1; j < 60; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!deg[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++], y = f[0][x];
        if (!--deg[y])
            que[r++] = y;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i] || id[i])
            continue;
        cnt++;
        for (int x = i; !id[x]; x = f[0][x])
        {
            id[x] = cnt;
            pos[x] = len[cnt]++;
        }
    }
    while (r)
    {
        int x = que[--r];
        h[x] = h[f[0][x]] + 1;
    }
    while (q--)
    {
        int s, u, v;
        long long k;
        scanf("%d%lld%d%d", &s, &k, &u, &v);
        printf("%d\n", solve(s, k, u, v));
    }
}
