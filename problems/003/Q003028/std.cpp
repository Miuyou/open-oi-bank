#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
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
int p, fac[N], inv[N];
void prepare(int v)
{
    fac[0] = 1;
    for (int i = 1; i <= v; ++i)
        fac[i] = 1LL * fac[i - 1] * i % p;
    inv[v] = power(fac[v], p - 2, p);
    for (int i = v; i; --i)
        inv[i - 1] = 1LL * inv[i] * i % p;
}
int choose(int n, int k)
{
    if (k > n)
        return 0;
    return 1LL * fac[n] * inv[k] % p * inv[n - k] % p;
}
int lucas(long long n, long long k)
{
    long long ans = 1;
    while (k)
    {
        ans = ans * choose(n % p, k % p) % p;
        n /= p;
        k /= p;
    }
    return ans;
}
int main()
{
    long long n;
    int a, b, q;
    scanf("%lld%d%d%d%d", &n, &a, &b, &p, &q);
    prepare(p - 1);
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        if (k > n)
            puts("0");
        else
        {
            long long ans = lucas(n, k);
            ans = ans * power(a, n - k, p) % p;
            ans = ans * power(b, k, p) % p;
            printf("%lld\n", ans);
        }
    }
}
