#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int l[N], r[N], pri[N], sz[N];
long long a[N];
void up(int p)
{
    sz[p] = sz[l[p]] + sz[r[p]] + 1;
}
void split(int p, long long x, int &u, int &v)
{
    if (!p)
    {
        u = v = 0;
        return;
    }
    if (a[p] <= x)
    {
        u = p;
        split(r[p], x, r[p], v);
    }
    else
    {
        v = p;
        split(l[p], x, u, l[p]);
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
long long kth(int p, int k)
{
    while (k != sz[l[p]] + 1)
    {
        if (k <= sz[l[p]])
            p = l[p];
        else
        {
            k -= sz[l[p]] + 1;
            p = r[p];
        }
    }
    return a[p];
}
int main()
{
    int q, root = 0, n = 0, s = 1;
    long long b = 0;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int u, v;
            a[++n] = s * (x - b);
            sz[n] = 1;
            split(root, a[n], u, v);
            root = merge(merge(u, n), v);
        }
        else if (op == 2)
        {
            s = -s;
            b = x - b;
        }
        else
        {
            if (s < 0)
                x = n - x + 1;
            printf("%lld\n", s * kth(root, x) + b);
        }
    }
}
