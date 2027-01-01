#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N], hist[N], top;
long long diff[N];
pair<int, long long> find(int x)
{
    long long v = 0;
    while (fa[x] != x)
    {
        v += diff[x];
        x = fa[x];
    }
    return {x, v};
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 2)
        {
            if (!top)
                continue;
            int v = hist[top--];
            if (v)
            {
                sz[fa[v]] -= sz[v];
                fa[v] = v;
                diff[v] = 0;
            }
            continue;
        }
        scanf("%d%d", &x, &y);
        auto [u, a] = find(x);
        auto [v, b] = find(y);
        if (op == 3)
        {
            if (u != v)
                puts("?");
            else
                printf("%lld\n", b - a);
            continue;
        }
        long long d;
        scanf("%lld", &d);
        d += a - b;
        if (u == v)
        {
            if (d == 0)
                hist[++top] = 0;
            puts(d == 0 ? "1" : "0");
            continue;
        }
        if (sz[u] < sz[v])
        {
            swap(u, v);
            d = -d;
        }
        hist[++top] = v;
        fa[v] = u;
        sz[u] += sz[v];
        diff[v] = d;
        puts("1");
    }
}
