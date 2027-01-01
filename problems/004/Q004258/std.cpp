#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    init(n);
    for (int i = 0; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        if (i >= k)
            printf("%lld%c", x * fac[i] % mod * inv[i - k] % mod, i == n ? '\n' : ' ');
    }
    if (k > n)
        puts("0");
}
