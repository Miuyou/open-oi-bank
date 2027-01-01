#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int l[N], r[N], sz[N], pri[N];
int fa[N];
long long sum[N], best[N], w[N];
int who[N], n;
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    if (l[p])
        fa[l[p]] = p;
    if (r[p])
        fa[r[p]] = p;
    fa[p] = 0;
    int a = l[p], b = r[p];
    sum[p] = sum[a] + w[p] + sum[b];
    best[p] = best[a];
    who[p] = who[a];
    long long now = sum[a] + w[p];
    if (p <= n && (!who[p] || now > best[p]))
    {
        best[p] = now;
        who[p] = p;
    }
    if (who[b] && (!who[p] || now + best[b] > best[p]))
    {
        best[p] = now + best[b];
        who[p] = who[b];
    }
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
    {
        fa[x + y] = 0;
        return x + y;
    }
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
int rt;
vector<int> e[N];
void build(int u)
{
    up(u);
    rt = merge(rt, u);
    for (int v : e[u])
        build(v);
    up(u + n);
    rt = merge(rt, u + n);
}
int take(int x)
{
    int a, b, c;
    split(rt, pos(x + n), b, c);
    split(b, pos(x) - 1, a, b);
    rt = merge(a, c);
    return b;
}
void insertAt(int y, int b)
{
    int a, c;
    split(rt, pos(y + n) - 1, a, c);
    rt = merge(merge(a, b), c);
}
void change(int p, long long v)
{
    int a, b, c;
    split(rt, pos(p), a, c);
    split(a, sz[a] - 1, a, b);
    w[p] = v;
    up(p);
    rt = merge(merge(a, b), c);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &w[i]);
        w[i + n] = -w[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        e[x].push_back(i);
    }
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + 2 * n + 1, 1);
    shuffle(pri + 1, pri + 2 * n + 1, rng);
    build(1);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 3)
        {
            int a, b, c;
            split(rt, pos(x + n), b, c);
            split(b, pos(x) - 1, a, b);
            printf("%lld %d\n", sum[a] + best[b], who[b]);
            rt = merge(merge(a, b), c);
            continue;
        }
        scanf("%d", &y);
        if (op == 1)
        {
            int b = take(x);
            insertAt(y, b);
        }
        else
        {
            change(x, y);
            change(x + n, -y);
        }
    }
}
