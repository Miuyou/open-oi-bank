#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int l[N], r[N], sz[N], pri[N];
int fa[N];
int cnt[N], on[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    if (l[p])
        fa[l[p]] = p;
    if (r[p])
        fa[r[p]] = p;
    fa[p] = 0;
    cnt[p] = cnt[l[p]] + cnt[r[p]] + on[p];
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
int n, rt;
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
int kth(int p, int k)
{
    if (cnt[p] < k)
        return 0;
    while (p)
    {
        int t = cnt[l[p]];
        if (k <= t)
            p = l[p];
        else if (k <= t + on[p])
            return p;
        else
        {
            k -= t + on[p];
            p = r[p];
        }
    }
    return 0;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &on[i]);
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
        int op, x, y, a, b, c;
        scanf("%d%d", &op, &x);
        if (op == 2)
        {
            split(rt, pos(x), a, c);
            split(a, sz[a] - 1, a, b);
            on[x] ^= 1;
            up(x);
            rt = merge(merge(a, b), c);
            continue;
        }
        scanf("%d", &y);
        if (op == 1)
        {
            b = take(x);
            insertAt(y, b);
        }
        else
        {
            split(rt, pos(x + n), b, c);
            split(b, pos(x) - 1, a, b);
            printf("%d\n", kth(b, y));
            rt = merge(merge(a, b), c);
        }
    }
}
