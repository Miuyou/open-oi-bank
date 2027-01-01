#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
long long sum[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    sum[p] = sum[l[p]] + v[p] + sum[r[p]];
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (k <= sz[l[p]])
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    else
    {
        x = p;
        split(r[p], k - sz[l[p]] - 1, r[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
int main()
{
    int n, q, root[2] = {};
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &v[i]);
        up(i);
        int d = i % 2;
        root[d] = merge(root[d], i);
    }
    while (q--)
    {
        int op, a, b, x[2], y[2], z[2];
        scanf("%d%d%d", &op, &a, &b);
        for (int d = 0; d < 2; ++d)
        {
            int start = (a - 1 + d) / 2;
            int len = op == 1 ? (b - a + 1) / 2 : (b + d) / 2 - start;
            split(root[d], start, x[d], y[d]);
            split(y[d], len, y[d], z[d]);
        }
        if (op == 1)
            swap(y[0], y[1]);
        else
            printf("%lld\n", sum[y[0]] + sum[y[1]]);
        for (int d = 0; d < 2; ++d)
            root[d] = merge(merge(x[d], y[d]), z[d]);
    }
}
