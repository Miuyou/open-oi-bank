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
void ntt(vector<int> &a, bool inv)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        int k = n >> 1;
        for (; j & k; k >>= 1)
            j ^= k;
        j ^= k;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1)
    {
        long long w = power(3, (mod - 1) / len);
        if (inv)
            w = power(w, mod - 2);
        for (int i = 0; i < n; i += len)
        {
            long long z = 1;
            for (int j = i; j < i + len / 2; ++j)
            {
                int x = a[j], y = a[j + len / 2] * z % mod;
                a[j] = x + y;
                if (a[j] >= mod)
                    a[j] -= mod;
                a[j + len / 2] = x - y;
                if (a[j + len / 2] < 0)
                    a[j + len / 2] += mod;
                z = z * w % mod;
            }
        }
    }
    if (inv)
    {
        long long t = power(n, mod - 2);
        for (int &x : a)
            x = x * t % mod;
    }
}
vector<int> mul(vector<int> a, vector<int> b)
{
    int m = a.size() + b.size() - 1, n = 1;
    if (m <= 48)
    {
        vector<int> c(m);
        for (int i = 0; i < (int)a.size(); ++i)
            for (int j = 0; j < (int)b.size(); ++j)
                c[i + j] = (c[i + j] + 1LL * a[i] * b[j]) % mod;
        return c;
    }
    while (n < m)
        n <<= 1;
    a.resize(n);
    b.resize(n);
    ntt(a, 0);
    ntt(b, 0);
    for (int i = 0; i < n; ++i)
        a[i] = 1LL * a[i] * b[i] % mod;
    ntt(a, 1);
    a.resize(m);
    return a;
}
const int N = 100010;
long long fac[N], inv[N];
int main()
{
    int n;
    cin >> n;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
    vector<int> a[3];
    for (int i = 0; i < 3; ++i)
    {
        string s;
        cin >> s;
        a[i].resize(n + 1);
        for (int j = 0; j <= n; ++j)
            if (s[j] == '1')
                a[i][j] = inv[j];
    }
    vector<int> f = mul(mul(a[0], a[1]), a[2]);
    for (int i = 0; i <= n; ++i)
        cout << f[i] * fac[i] % mod << " ";
}
