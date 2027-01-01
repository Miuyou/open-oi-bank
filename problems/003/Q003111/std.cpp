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
    int n = s.size();
    init(n);
    for (char x : s)
        ++c[x - 'a'];
    long long d = 1;
    for (int x : c)
        d = d * inv[x] % mod;
    while (q--)
    {
        string t;
        cin >> t;
        int m = t.size();
        if (m > n)
        {
            cout << "0\n";
            continue;
        }
        long long ans = d * fac[n - m] % mod * (n - m + 1) % mod;
        for (char x : t)
            ans = ans * c[x - 'a']-- % mod;
        for (char x : t)
            ++c[x - 'a'];
        cout << ans << "\n";
    }
}
