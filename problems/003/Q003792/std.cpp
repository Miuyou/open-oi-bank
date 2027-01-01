#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int n[200005], b[200005], f[N], g[N];
int main()
{
    int q, m, v = 1;
    scanf("%d%d", &q, &m);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &n[i], &b[i]);
        v = max(v, n[i]);
    }
    sieve(v);
    for (int i = 2; i <= v; ++i)
    {
        if (!bad[i])
        {
            g[i] = 1;
            for (int x = i;; x *= i)
            {
                f[x] = 1;
                if (x > v / i)
                    break;
            }
        }
        f[i] += f[i - 1];
        g[i] += g[i - 1];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", power(b[i], f[n[i]], m), power(b[i], g[n[i]], m));
}
