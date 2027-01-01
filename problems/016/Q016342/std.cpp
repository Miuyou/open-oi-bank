#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
long long fac[N], inv[N];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return fac[n] * inv[m] % mod * inv[n - m] % mod;
}
int sa[N], rk[N], tmp[N], h[N];
long long d[N];
void build(const string &s, int n)
{
    for (int i = 1; i <= n; ++i)
    {
        sa[i] = i;
        rk[i] = s[i] - 'a' + 1;
    }
    for (int k = 1; k < n; k *= 2)
    {
        auto key = [&](int i)
        {
            return make_pair(rk[i], i + k <= n ? rk[i + k] : 0);
        };
        sort(sa + 1, sa + n + 1, [&](int x, int y)
             { return key(x) < key(y); });
        tmp[sa[1]] = 1;
        for (int i = 2; i <= n; ++i)
            tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i]) != key(sa[i - 1]));
        for (int i = 1; i <= n; ++i)
            rk[i] = tmp[i];
    }
    for (int i = 1; i <= n; ++i)
        rk[sa[i]] = i;
    for (int i = 1, len = 0; i <= n; ++i)
    {
        if (rk[i] == 1)
        {
            len = 0;
            continue;
        }
        int j = sa[rk[i] - 1];
        while (i + len <= n && j + len <= n && s[i + len] == s[j + len])
            ++len;
        h[rk[i]] = len;
        if (len)
            --len;
    }
}
int main()
{
    int n, k, m;
    string s, b;
    cin >> n >> k >> m >> s >> b;
    s = " " + s;
    b = " " + b;
    build(s, n);
    vector<int> w(n + 1);
    for (int i = 1; i <= n - k + 1; ++i)
        cin >> w[i];
    int g = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = sa[i];
        if (x + k - 1 > n)
            continue;
        if (h[i] < k)
            ++g;
        if (b[x] == '1')
        {
            ans += w[x];
            d[g] -= w[x];
        }
        else
            d[g] += w[x];
    }
    if (g < m)
    {
        cout << "-1 0";
        return 0;
    }
    if (!m)
    {
        cout << ans << " 1";
        return 0;
    }
    sort(d + 1, d + g + 1);
    for (int i = 1; i <= m; ++i)
        ans += d[i];
    int u = lower_bound(d + 1, d + g + 1, d[m]) - d - 1;
    int v = upper_bound(d + 1, d + g + 1, d[m]) - d - 1 - u;
    init(g);
    cout << ans << " " << C(v, m - u);
}
