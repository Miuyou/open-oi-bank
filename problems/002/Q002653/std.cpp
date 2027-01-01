#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], l[N], r[N], sz[N];
long long a[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void merge(int x, int y)
{
    if (!f[y])
        return;
    x = find(x);
    y = find(y);
    if (sz[x] < sz[y])
        swap(x, y);
    f[y] = x;
    sz[x] += sz[y];
    l[x] = min(l[x], l[y]);
    r[x] = max(r[x], r[y]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    while (q--)
    {
        int d, p, last = 0;
        long long v;
        scanf("%d%d%lld", &d, &p, &v);
        while (v && p >= 1 && p <= n)
        {
            if (f[p])
            {
                int u = find(p);
                p = d == 1 ? r[u] + 1 : l[u] - 1;
                continue;
            }
            long long t = min(v, a[p]);
            last = p;
            a[p] -= t;
            v -= t;
            if (!a[p])
            {
                f[p] = l[p] = r[p] = p;
                sz[p] = 1;
                merge(p, p - 1);
                merge(p, p + 1);
            }
        }
        printf("%d %lld\n", last, v);
    }
}
