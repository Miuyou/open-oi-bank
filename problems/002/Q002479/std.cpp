#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long a, b, u, v, n;
} f[500010], g[500010], v[500010];
int m;
node join(node x, node y)
{
    node z;
    z.a = x.a * y.a % m;
    z.b = (x.b * y.a + y.b) % m;
    z.u = (x.u * y.a + x.a * y.u) % m;
    z.v = (x.v * y.a + x.n * y.b + x.b * y.u + y.v) % m;
    z.n = x.n + y.n;
    return z;
}
int main()
{
    int q, l = 0, r = 0;
    scanf("%d%d", &q, &m);
    f[0] = g[0] = {1, 0, 0, 0, 0};
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            r++;
            scanf("%lld%lld", &v[r].a, &v[r].b);
            v[r].u = v[r].n = 1;
            g[r] = join(g[r - 1], v[r]);
        }
        else if (op == 2)
        {
            if (!l)
                while (r)
                {
                    l++;
                    f[l] = join(v[r--], f[l - 1]);
                }
            if (l)
                l--;
        }
        else
        {
            int x;
            scanf("%d", &x);
            node t = join(f[l], g[r]);
            printf("%lld\n", (t.u * x + t.v) % m);
        }
    }
}
