#include <bits/stdc++.h>
using namespace std;
const int N = 9000 + 10;
const int M = 6500000 + 10;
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
        update(rt[i], 0, 2 * V - 1, v, d);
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
int kth(int k)
{
    int l = 0, r = 2 * V - 1;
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
void change(int x, int d)
{
    if (x >= 2 && x <= n)
        add(x, a[x] - a[x - 1] + V, d);
}
int main()
{
    int q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        change(i, 1);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            change(x, -1);
            change(x + 1, -1);
            a[x] = y;
            change(x, 1);
            change(x + 1, 1);
            continue;
        }
        int k;
        scanf("%d", &k);
        init(x + 1, y);
        int ans = kth(k ^ last) - V;
        printf("%d\n", ans);
        last = abs(ans);
    }
}
