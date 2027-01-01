#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
struct node
{
    int lo, hi;
} f[19][N];
node merge(node x, node y)
{
    int p = x.lo, q = x.hi;
    if (a[y.lo] < a[p] || (a[y.lo] == a[p] && y.lo < p))
        p = y.lo;
    if (a[y.hi] > a[q] || (a[y.hi] == a[q] && y.hi < q))
        q = y.hi;
    return {p, q};
}
node query(int l, int r)
{
    int k = __lg(r - l + 1);
    return merge(f[k][l], f[k][r - (1 << k) + 1]);
}
int test(int l, int r, int p)
{
    node t;
    if (p == l)
        t = query(l + 1, r);
    else if (p == r)
        t = query(l, r - 1);
    else
        t = merge(query(l, p - 1), query(p + 1, r));
    return a[t.hi] - a[t.lo];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[0][i] = {i, i};
    }
    for (int k = 1; (1 << k) <= n; ++k)
    {
        for (int i = 1; i + (1 << k) - 1 <= n; ++i)
        {
            f[k][i] = merge(f[k - 1][i], f[k - 1][i + (1 << (k - 1))]);
        }
    }
    int z = 0;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        l = (l + z) % n + 1;
        r = (r + z) % n + 1;
        if (l > r)
            swap(l, r);
        if (l == r)
            z = 0;
        else
        {
            node u = query(l, r);
            z = min(test(l, r, u.lo), test(l, r, u.hi));
        }
        printf("%d\n", z);
    }
}
