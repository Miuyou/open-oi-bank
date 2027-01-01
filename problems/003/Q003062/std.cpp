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
int fac[N], p;
struct Fact
{
    long long e;
    int u;
};
Fact get(long long n)
{
    long long e = 0;
    int u = 1;
    while (n)
    {
        u = 1LL * u * fac[n % p] % p;
        n /= p;
        e += n;
        if (n % 2)
            u = p - u;
    }
    return {e, u};
}
int main()
{
    int q;
    scanf("%d%d", &p, &q);
    fac[0] = 1;
    for (int i = 1; i < p; ++i)
        fac[i] = 1LL * fac[i - 1] * i % p;
    while (q--)
    {
        long long n, k;
        scanf("%lld%lld", &n, &k);
        Fact a = get(n), b = get(k), c = get(n - k);
        int v = 1LL * b.u * c.u % p;
        int u = 1LL * a.u * power(v, p - 2, p) % p;
        printf("%lld %d\n", a.e - b.e - c.e, u);
    }
}
