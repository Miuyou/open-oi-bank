#include <bits/stdc++.h>
using namespace std;
const int N = 600000 + 10;
int f[N], sz[N];
long long s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int merge(int x, int y)
{
    if (sz[x] < sz[y])
        swap(x, y);
    f[y] = x;
    sz[x] += sz[y];
    s[x] += s[y];
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n * 2; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        if (i <= n)
            scanf("%lld", &s[i]);
    }
    long long ans = 0;
    bool ok = 1;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (!ok)
        {
            puts("-1");
            continue;
        }
        int a = find(x), b = find(x + n), c = find(y), d = find(y + n);
        if (a == c)
            ok = 0;
        else if (a != d)
        {
            ans -= min(s[a], s[b]) + min(s[c], s[d]);
            int u = merge(a, d), v = merge(b, c);
            ans += min(s[u], s[v]);
        }
        printf("%lld\n", ok ? ans : -1);
    }
}
