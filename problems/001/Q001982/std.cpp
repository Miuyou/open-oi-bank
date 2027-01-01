#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int hi[N], f[N], g[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    for (int x = 2; x <= n; ++x)
    {
        int a = x / lp[x];
        hi[x] = max(lp[x], hi[a]);
        int b = x / hi[x];
        f[x] = b + f[b];
        g[x] = a + g[a];
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%d %d\n", f[x], g[x]);
    }
}
