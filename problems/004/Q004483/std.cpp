#include <bits/stdc++.h>
using namespace std;
struct Node
{
    long long s, lo, hi, d;
};
Node join(Node a, Node b)
{
    return {a.s + b.s, min(a.lo, a.s + b.lo), max(a.hi, a.s + b.hi),
            max({a.d, b.d, a.hi - a.s - b.lo})};
}
const int N = 100010;
Node a[N], f[17][N];
void build(int n)
{
    for (int k = 0; (1 << k) < n; ++k)
    {
        int d = 1 << k;
        for (int l = 0; l + d < n; l += 2 * d)
        {
            int m = l + d, r = min(n, l + 2 * d);
            f[k][m - 1] = a[m - 1];
            for (int i = m - 2; i >= l; --i)
                f[k][i] = join(a[i], f[k][i + 1]);
            f[k][m] = a[m];
            for (int i = m + 1; i < r; ++i)
                f[k][i] = join(f[k][i - 1], a[i]);
        }
    }
}
Node query(int l, int r)
{
    if (l == r)
        return a[l];
    int k = 31 - __builtin_clz(l ^ r);
    return join(f[k][l], f[k][r]);
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 0; i < n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        a[i] = {x, min(0LL, x), max(0LL, x), max(0LL, -x)};
    }
    build(n);
    while (q--)
    {
        int l, r;
        long long c;
        scanf("%d%d%lld", &l, &r, &c);
        Node t = query(l - 1, r - 1);
        printf("%lld\n", t.d <= c ? -t.lo : -1LL);
    }
}
