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
const int N = 65536;
int c[N * 2], ans[N + 1];
struct node
{
    vector<int> pre, suf;
};
vector<int> join(const vector<int> &a, const vector<int> &b, int w, int old, int now)
{
    vector<int> f(a.size() + b.size() - 1);
    for (int i = 0; i < (int)a.size(); ++i)
        f[i] = a[i];
    for (int i = 0; i < (int)b.size(); ++i)
        f[i + w] += b[i];
    --f[old];
    ++f[now];
    return f;
}
node solve(int u, int len)
{
    if (len == 1)
    {
        ++ans[c[u]];
        vector<int> a(2);
        a[c[u]] = 1;
        return {a, a};
    }
    int x = u * 2, y = x + 1, old = c[x] + c[y];
    node a = solve(x, len / 2), b = solve(y, len / 2);
    vector<int> f = mul(a.suf, b.pre);
    f[old] = (f[old] + mod - 1) % mod;
    f[c[u]] = (f[c[u]] + 1) % mod;
    for (int i = 0; i <= len; ++i)
        ans[i] = (ans[i] + f[i]) % mod;
    return {join(a.pre, b.pre, c[x], old, c[u]), join(b.suf, a.suf, c[y], old, c[u])};
}
int main()
{
    int h;
    cin >> h;
    int n = 1 << h;
    for (int i = 1; i < 2 * n; ++i)
        cin >> c[i];
    solve(1, n);
    for (int i = 0; i <= n; ++i)
        cout << ans[i] << " ";
}
