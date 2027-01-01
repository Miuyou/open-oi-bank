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
const int N = 1 << 20;
int u[N], v[N], x[26], y[26], a[26], b[26];
long long f[26], g[26];
int main()
{
    long long n;
    string s, t;
    cin >> n >> s >> t;
    for (char c : s)
        x[c - 'a'] = 1;
    for (char c : t)
        y[c - 'a'] = 1;
    int m = 0;
    for (int i = 0; i < 26; ++i)
        if (x[i] || y[i])
        {
            a[m] = x[i];
            b[m++] = y[i];
        }
    for (int i = 0; i <= m; ++i)
    {
        f[i] = power(i, (n + 1) / 2);
        g[i] = power(i, n / 2);
    }
    long long ans = 0;
    for (int i = 0; i < (1 << m); ++i)
    {
        if (i)
        {
            int j = i & (i - 1), k = __builtin_ctz(i);
            u[i] = u[j] + a[k];
            v[i] = v[j] + b[k];
        }
        long long w = f[s.size() - u[i]] * g[t.size() - v[i]] % mod;
        ans += (__builtin_parity(i) ? -w : w);
    }
    cout << (ans % mod + mod) % mod << "\n";
}
