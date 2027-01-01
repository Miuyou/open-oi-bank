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
    int n, m;
    cin >> n >> m;
    init(m);
    int last = 0, u = 0;
    long long ways = 1, total = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        int v = m + 1;
        if (i <= n)
            scanf("%d", &v);
        if (!v)
            continue;
        int r = i - last - 1;
        if (v - u - 1 < r)
        {
            cout << "0 0\n";
            return 0;
        }
        ways = ways * C(v - u - 1, r) % mod;
        total = (total + 1LL * r * (u + v)) % mod;
        if (i <= n)
            total = (total + 2 * v) % mod;
        last = i;
        u = v;
    }
    cout << ways << " " << ways * total % mod * ((mod + 1) / 2) % mod << "\n";
}
