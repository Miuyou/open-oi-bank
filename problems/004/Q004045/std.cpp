#include <bits/stdc++.h>
using namespace std;
const int N = 600000 + 10;
int l[N], r[N], sz[N], pri[N];
int fa[N];
long long val[N], tag[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    if (l[p])
        fa[l[p]] = p;
    if (r[p])
        fa[r[p]] = p;
    fa[p] = 0;
}
void add(int p, long long x)
{
    if (!p)
        return;
    tag[p] += x;
    val[p] += x;
}
void push(int p)
{
    if (tag[p])
    {
        add(l[p], tag[p]);
        add(r[p], tag[p]);
        tag[p] = 0;
    }
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    push(p);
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
    {
        fa[x + y] = 0;
        return x + y;
    }
    if (pri[x] < pri[y])
    {
        push(x);
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    push(y);
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
int pos(int p)
{
    int t = sz[l[p]] + 1;
    while (fa[p])
    {
        int x = fa[p];
        if (p == r[x])
            t += sz[l[x]] + 1;
        p = x;
    }
    return t;
}
int root(int p)
{
    while (fa[p])
        p = fa[p];
    return p;
}
int turn(int p)
{
    int a, b;
    split(root(p), pos(p) - 1, a, b);
    return merge(b, a);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int m = n + 2 * q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + m + 1, 1);
    shuffle(pri + 1, pri + m + 1, rng);
    for (int i = 1; i <= m; ++i)
        sz[i] = 1;
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            int a = turn(x), b = turn(y);
            int k = n + 2 * i;
            merge(merge(a, k - 1), merge(b, k));
        }
        if (op == 2)
        {
            int k = n + 2 * x, a, b, c;
            int p = turn(k - 1);
            split(p, 1, a, b);
            split(b, pos(k) - 1, a, c);
            split(c, 1, b, c);
        }
        if (op == 3)
        {
            scanf("%d", &y);
            add(root(x), y);
        }
        if (op == 4)
        {
            long long ans = val[x];
            for (int p = fa[x]; p; p = fa[p])
                ans += tag[p];
            printf("%lld\n", ans);
        }
    }
}
