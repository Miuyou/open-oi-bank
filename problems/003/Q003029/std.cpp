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
vector<int> sum[64];
int d, all[64];
int solve(long long t)
{
    long long f = 1;
    for (int i = 0; i < d; ++i)
    {
        int x = t % p;
        t /= p;
        auto &s = sum[i];
        int a = min(x, (int)s.size() - 1);
        int b = min(x + 1, (int)s.size() - 1);
        int c = (s[b] - s[a] + p) % p;
        f = (1LL * all[i] * s[a] + f * c) % p;
    }
    return f;
}
int main()
{
    long long n;
    int q;
    scanf("%lld%d%d", &n, &p, &q);
    prepare(p - 1);
    all[0] = 1;
    do
    {
        int x = n % p;
        n /= p;
        sum[d].resize(x + 2);
        for (int i = 0; i <= x; ++i)
            sum[d][i + 1] = (sum[d][i] + choose(x, i)) % p;
        all[d + 1] = 1LL * all[d] * sum[d].back() % p;
        ++d;
    } while (n);
    while (q--)
    {
        long long t;
        scanf("%lld", &t);
        printf("%d\n", solve(t));
    }
}
