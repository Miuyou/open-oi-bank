#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int cnt)
{
    for (int i = 1; i <= cnt; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w;
} a[N];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}

long long b[N], sum[N];
int w[N];
int main()
{
    int q;
    scanf("%d%d%d", &n, &m, &q);
    init(n);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &b[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].w);
    sort(a + 1, a + m + 1, cmp);
    for (int i = 1; i <= m; ++i)
    {
        int x = get(a[i].x), y = get(a[i].y);
        w[i] = a[i].w;
        sum[i] = sum[i - 1];
        if (x == y)
            continue;
        sum[i] += b[x] * b[y];
        join(x, y);
        b[get(x)] = b[x] + b[y];
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int x = lower_bound(w + 1, w + m + 1, l) - w - 1,
            y = upper_bound(w + 1, w + m + 1, r) - w - 1;
        printf("%lld\n", sum[y] - sum[x]);
    }
}
