#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
const int mod = 998244353;
int f[N], sz[N], d[N], pw[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    int y = f[x];
    f[x] = find(y);
    d[x] = (d[x] + d[y]) % 3;
    return f[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    pw[0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        if (i)
            pw[i] = 3LL * pw[i - 1] % mod;
    }
    int k = n;
    while (q--)
    {
        int x, y, c;
        scanf("%d%d%d", &x, &y, &c);
        int u = find(x), v = find(y);
        int t = (c - d[x] + d[y] + 3) % 3;
        if (u == v)
        {
            printf("%d %d\n", t == 0, pw[k]);
            continue;
        }
        if (sz[u] < sz[v])
        {
            f[u] = v;
            d[u] = t;
            sz[v] += sz[u];
        }
        else
        {
            f[v] = u;
            d[v] = (3 - t) % 3;
            sz[u] += sz[v];
        }
        k--;
        printf("1 %d\n", pw[k]);
    }
}
