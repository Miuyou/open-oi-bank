#include <bits/stdc++.h>
using namespace std;
struct Func
{
    long long x, a, b;
    long long get(long long v)
    {
        if (!x)
            return v;
        return v < x ? a : b;
    }
} t[800010];
Func join(Func l, Func r)
{
    if (!r.x)
        return l;
    return {r.x, l.get(r.a), l.get(r.b)};
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        long long x;
        cin >> x;
        t[u] = {x, x, x - 1};
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    t[u] = join(t[u * 2], t[u * 2 + 1]);
}
void change(int u, int l, int r, int p, long long x)
{
    if (l == r)
    {
        t[u] = {x, x, x - 1};
        return;
    }
    int m = (l + r) / 2;
    if (p <= m)
        change(u * 2, l, m, p, x);
    else
        change(u * 2 + 1, m + 1, r, p, x);
    t[u] = join(t[u * 2], t[u * 2 + 1]);
}
Func ask(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[u];
    int m = (l + r) / 2;
    if (b <= m)
        return ask(u * 2, l, m, a, b);
    if (a > m)
        return ask(u * 2 + 1, m + 1, r, a, b);
    return join(ask(u * 2, l, m, a, b), ask(u * 2 + 1, m + 1, r, a, b));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l;
        long long r;
        cin >> op >> l >> r;
        if (op == 1)
            change(1, 1, n, l, r);
        else
            cout << ask(1, 1, n, l, r).get(0) << "\n";
    }
}
