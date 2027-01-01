#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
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
int a[200005], e[N];
int main()
{
    int n, m, v = 1;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    int z = 0;
    long long prod = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int d = lp[x];
            int old = (e[d] + 1) % m;
            if (!old)
                --z;
            else
                prod = prod * power(old, m - 2, m) % m;
            ++e[d];
            int now = (e[d] + 1) % m;
            if (!now)
                ++z;
            else
                prod = prod * now % m;
            x /= d;
        }
        printf("%lld%c", z ? 0 : prod, i == n ? '\n' : ' ');
    }
}
