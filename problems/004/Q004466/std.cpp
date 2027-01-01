#include <bits/stdc++.h>
using namespace std;
int mod;
struct Node
{
    long long p, s;
};
Node join(Node x, Node y)
{
    return {x.p * y.p % mod, (x.s + x.p * y.s) % mod};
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
    int n, q, x;
    scanf("%d%d%d", &n, &q, &mod);
    for (int i = 0; i < n; ++i)
    {
        scanf("%d", &x);
        a[i] = {x % mod, x % mod};
    }
    build(n);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", query(l - 1, r - 1).s);
    }
}
