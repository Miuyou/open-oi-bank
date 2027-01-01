#include <bits/stdc++.h>
using namespace std;
const int N = 12000 + 10;
const int M = 5400000 + 10;
const int V = 1 << 15;
int n, tot, rt[N], ch[M][2], a[N];
int cnt[M];
long long sum[M];
int roots[64], sgn[64], t;
void update(int &p, int l, int r, int v, int d)
{
    if (!p)
        p = ++tot;
    cnt[p] += d;
    sum[p] += 1LL * v * d;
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
long long sumSide(int d)
{
    long long s = 0;
    for (int i = 1; i <= t; ++i)
        s += sgn[i] * sum[ch[roots[i]][d]];
    return s;
}
void down(int d)
{
    for (int i = 1; i <= t; ++i)
        roots[i] = ch[roots[i]][d];
}
long long bestSum(int x, int y, int k)
{
    init(x, y);
    long long s = 0;
    int l = 0, r = V - 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        int c = countSide(1);
        if (c >= k)
        {
            l = m + 1;
            down(1);
        }
        else
        {
            k -= c;
            s += sumSide(1);
            r = m;
            down(0);
        }
    }
    return s + 1LL * k * l;
}
int cost(int x, int y, int k, int h)
{
    init(x, y);
    int l = 0, r = V - 1, c = 0;
    long long s = 0;
    while (l < r)
    {
        int m = (l + r) / 2;
        if (h <= m)
        {
            c += countSide(1);
            s += sumSide(1);
            r = m;
            down(0);
        }
        else
        {
            l = m + 1;
            down(1);
        }
    }
    for (int i = 1; i <= t; ++i)
    {
        c += sgn[i] * cnt[roots[i]];
        s += sgn[i] * sum[roots[i]];
    }
    if (c >= k)
        return 0;
    return (k - c) * h - (bestSum(x, y, k) - s);
}
int main()
{
    int q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(i, a[i], 1);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            add(x, a[x], -1);
            a[x] = y;
            add(x, y, 1);
        }
        else
        {
            int k, h;
            scanf("%d%d", &k, &h);
            last = cost(x, y, k ^ last, h ^ last);
            printf("%d\n", last);
        }
    }
}
