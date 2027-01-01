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
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    if (r > min(n, m))
    {
        cout << "0\n";
        return 0;
    }
    init(max(n, m));
    long long pre = C(m, r) * fac[n] % mod * inv[n - r] % mod;
    n -= r;
    m -= r;
    long long s = 0;
    for (int i = 0; i <= min(n, m); ++i)
    {
        long long t = C(m, i) * fac[n] % mod * inv[n - i] % mod;
        t = t * power(m - i, n - i) % mod;
        s += (i % 2 ? -t : t);
    }
    cout << (s % mod + mod) * pre % mod << "\n";
}
