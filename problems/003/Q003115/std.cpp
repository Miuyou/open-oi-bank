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
int c[26];
int main()
{
    string s;
    int q;
    cin >> s >> q;
    init(s.size() / 2);
    for (char x : s)
        ++c[x - 'a'];
    while (q--)
    {
        char x, y;
        cin >> x >> y;
        --c[x - 'a'];
        ++c[y - 'a'];
        int m = 0, d = 0;
        long long t = 1;
        for (int a : c)
        {
            m += a / 2;
            d += a % 2;
            t = t * inv[a / 2] % mod;
        }
        cout << 2 * m + (d > 0) << " " << t * fac[m] % mod * max(d, 1) % mod << "\n";
    }
}
