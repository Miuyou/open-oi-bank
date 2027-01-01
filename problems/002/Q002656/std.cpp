#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], pos[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int main()
{
    int m, d, q;
    cin >> m >> d >> q;
    for (int i = 0; i < m; ++i)
    {
        f[i] = pos[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        long long x;
        scanf("%lld", &x);
        int u = find(x % m), p = pos[u];
        printf("%d\n", p);
        if (p < 0)
            continue;
        int v = find((p + d) % m);
        if (u == v)
        {
            pos[u] = -1;
            continue;
        }
        int t = pos[v];
        if (sz[u] < sz[v])
            swap(u, v);
        f[v] = u;
        sz[u] += sz[v];
        pos[u] = t;
    }
}
