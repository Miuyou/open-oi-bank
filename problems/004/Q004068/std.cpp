#include <bits/stdc++.h>
using namespace std;
const int N = 12000 + 10;
const int M = 5400000 + 10;
const int V = 1 << 15;
int n, tot, rt[N], ch[M][2], a[N];
int cnt[M];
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
int countSide(int d)
{
    int s = 0;
    for (int i = 1; i <= t; ++i)
        s += sgn[i] * cnt[ch[roots[i]][d]];
    return s;
}
void down(int d)
{
    for (int i = 1; i <= t; ++i)
        roots[i] = ch[roots[i]][d];
}
long long cap[V + 1];
int solve(int x, int y, long long k)
{
    if (cap[V] - (y - x + 1) < k)
        return 0;
    init(x, y);
    int l = 0, r = V - 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        long long c = cap[m + 1] - cap[l] - countSide(0);
        if (k <= c)
        {
            r = m;
            down(0);
        }
        else
        {
            k -= c;
            l = m + 1;
            down(1);
        }
    }
    return l + 1;
}
int main()
{
    int m, q, last = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        scanf("%lld", &cap[i]);
    for (int i = 1; i <= V; ++i)
        cap[i] += cap[i - 1];
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(i, a[i] - 1, 1);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            add(x, a[x] - 1, -1);
            a[x] = y;
            add(x, y - 1, 1);
        }
        else
        {
            long long k;
            scanf("%lld", &k);
            last = solve(x, y, k ^ last);
            printf("%d\n", last);
        }
    }
}
