#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

struct node
{
    int p;
    long long a, b;
} f[N], g[N];
long long v[N], w[N];
int main()
{
    long long k;
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
        cin >> f[i].p;
    for (int i = 1; i <= n; ++i)
        cin >> v[i];
    for (int i = 1; i <= n; ++i)
        cin >> f[i].a;
    for (int i = 1; i <= n; ++i)
        cin >> f[i].b;
    while (k)
    {
        if (k & 1)
        {
            for (int i = 1; i <= n; ++i)
                w[i] = (f[i].a * v[f[i].p] + f[i].b) % m;
            copy(w + 1, w + n + 1, v + 1);
        }
        for (int i = 1; i <= n; ++i)
        {
            node x = f[i], y = f[x.p];
            g[i] = {y.p, x.a * y.a % m, (x.a * y.b + x.b) % m};
        }
        copy(g + 1, g + n + 1, f + 1);
        k >>= 1;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", v[i]);
}
