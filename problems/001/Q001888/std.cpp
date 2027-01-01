#include <bits/stdc++.h>
using namespace std;
const int N = 80000 + 10;
struct Node
{
    long long sum, pre, suf, best;
} a[30][N];
int f[30][N];
Node join(Node u, Node v)
{
    Node t;
    t.sum = u.sum + v.sum;
    t.pre = max(u.pre, u.sum + v.pre);
    t.suf = max(v.suf, v.sum + u.suf);
    t.best = max(max(u.best, v.best), u.suf + v.pre);
    return t;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[0][i]);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[0][i] = {x, x, x, x};
    }
    for (int j = 1; j < 30; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = f[j - 1][i];
            f[j][i] = f[j - 1][x];
            a[j][i] = join(a[j - 1][i], a[j - 1][x]);
        }
    }
    while (q--)
    {
        int s, k;
        scanf("%d%d", &s, &k);
        Node t = {};
        bool empty = true;
        for (int j = 0; k; ++j, k >>= 1)
        {
            if (!(k & 1))
                continue;
            if (empty)
                t = a[j][s];
            else
                t = join(t, a[j][s]);
            empty = false;
            s = f[j][s];
        }
        printf("%lld\n", t.best);
    }
}
