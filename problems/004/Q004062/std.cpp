#include <bits/stdc++.h>
using namespace std;
const int N = 12000 + 10;
const int M = 5400000 + 10;
const int V = 1 << 15;
int n, tot, rt[N], ch[M][2], a[N];
long long cnt[M];
int roots[64], sgn[64], t;
void update(int &p, int l, int r, int v, int d)
{
    if (!p)
        p = ++tot;
    cnt[p] += d;
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (v <= m)
        update(ch[p][0], l, m, v, d);
    else
        update(ch[p][1], m + 1, r, v, d);
}
void add(int x, int v, int d)
{
    for (int i = x; i <= n; i += i & -i)
        update(rt[i], 0, V - 1, v, d);
}
void take(int x, int k)
{
    for (int i = x; i; i -= i & -i)
    {
        roots[++t] = rt[i];
        sgn[t] = k;
    }
}
void init(int l, int r)
{
    t = 0;
    take(r, 1);
    take(l - 1, -1);
}
long long countSide(int d)
{
    long long s = 0;
    for (int i = 1; i <= t; ++i)
        s += sgn[i] * cnt[ch[roots[i]][d]];
    return s;
}
void down(int d)
{
    for (int i = 1; i <= t; ++i)
        roots[i] = ch[roots[i]][d];
}
int c[N];
int main()
{
    int q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &c[i]);
        add(i, a[i], c[i]);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            int w;
            scanf("%d", &w);
            add(x, a[x], -c[x]);
            a[x] = y;
            c[x] = w ^ last;
            add(x, a[x], c[x]);
            continue;
        }
        long long k, s = 0;
        scanf("%lld", &k);
        k ^= last;
        init(x, y);
        for (int i = 1; i <= t; ++i)
            s += sgn[i] * cnt[roots[i]];
        if (s < k)
        {
            puts("-1 0");
            last = 0;
            continue;
        }
        int l = 0, r = V - 1;
        while (l < r)
        {
            int m = (l + r) / 2;
            long long v = countSide(0);
            if (k <= v)
            {
                down(0);
                r = m;
            }
            else
            {
                k -= v;
                down(1);
                l = m + 1;
            }
        }
        last = l;
        printf("%d %lld\n", last, k);
    }
}
