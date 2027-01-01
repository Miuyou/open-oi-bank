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
int cut;
int countSide(int d)
{
    int s = 0;
    for (int i = 1; i <= t; ++i)
        s += sgn[i] * cnt[ch[roots[i]][d ^ (i > cut)]];
    return s;
}
void down(int d)
{
    for (int i = 1; i <= t; ++i)
        roots[i] = ch[roots[i]][d ^ (i > cut)];
}
int kth(int k)
{
    int l = 0, r = V - 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        int c = countSide(0);
        if (k <= c)
        {
            down(0);
            r = m;
        }
        else
        {
            k -= c;
            down(1);
            l = m + 1;
        }
    }
    return l;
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
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        l ^= last;
        r ^= last;
        if (op == 1)
        {
            add(l, a[l], -1);
            a[l] = r;
            add(l, r, 1);
            continue;
        }
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        init(l, r);
        cut = t;
        take(y ^ last, 1);
        take((x ^ last) - 1, -1);
        last = kth(k ^ last);
        printf("%d\n", last);
    }
}
