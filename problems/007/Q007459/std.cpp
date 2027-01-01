#include <bits/stdc++.h>
using namespace std;
const int P = 998244353, N = 205;
int n, m, s, t, f[N], g[N];
long long q;
struct Edge
{
    int u, v, w;
} e[1005];
int power(int a, int b)
{
    int r = 1;
    for (; b; b >>= 1, a = 1LL * a * a % P)
        if (b & 1)
            r = 1LL * r * a % P;
    return r;
}
vector<int> bm(const vector<int> &a)
{
    vector<int> c(1, 1), b(1, 1);
    int l = 0, shift = 1, old = 1;
    for (int i = 0; i < (int)a.size(); ++i)
    {
        int d = a[i];
        for (int j = 1; j <= l; ++j)
            d = (d + 1LL * c[j] * a[i - j]) % P;
        if (!d)
        {
            ++shift;
            continue;
        }
        vector<int> prev = c;
        int z = 1LL * d * power(old, P - 2) % P;
        c.resize(max(c.size(), b.size() + shift));
        for (int j = 0; j < (int)b.size(); ++j)
            c[j + shift] = (c[j + shift] - 1LL * z * b[j] % P + P) % P;
        if (2 * l <= i)
        {
            l = i + 1 - l;
            b = prev;
            old = d;
            shift = 1;
        }
        else
        {
            ++shift;
        }
    }
    c.resize(l + 1);
    c.erase(c.begin());
    for (int &x : c)
        x = (P - x) % P;
    return c;
}
vector<int> mul(const vector<int> &a, const vector<int> &b, const vector<int> &c)
{
    int k = c.size();
    vector<int> v(2 * k - 1);
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j)
            v[i + j] = (v[i + j] + 1LL * a[i] * b[j]) % P;
    for (int i = 2 * k - 2; i >= k; --i)
        for (int j = 1; j <= k; ++j)
            v[i - j] = (v[i - j] + 1LL * v[i] * c[j - 1]) % P;
    v.resize(k);
    return v;
}
int main()
{
    cin >> n >> m >> s >> t >> q;
    for (int i = 0; i < m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;
    vector<int> a;
    f[s] = 1;
    for (int i = 0; i < 2 * n; ++i)
    {
        a.push_back(f[t]);
        fill(g, g + n + 1, 0);
        for (int j = 0; j < m; ++j)
            g[e[j].v] = (g[e[j].v] + 1LL * f[e[j].u] * e[j].w) % P;
        copy(g, g + n + 1, f);
    }
    if (q < (int)a.size())
    {
        cout << a[q] << '\n';
        return 0;
    }
    vector<int> c = bm(a);
    int k = c.size();
    if (!k)
    {
        cout << 0 << '\n';
        return 0;
    }
    vector<int> r(k), x(k);
    r[0] = 1;
    if (k == 1)
        x[0] = c[0];
    else
        x[1] = 1;
    for (; q; q >>= 1, x = mul(x, x, c))
        if (q & 1)
            r = mul(r, x, c);
    int ans = 0;
    for (int i = 0; i < k; ++i)
        ans = (ans + 1LL * r[i] * a[i]) % P;
    cout << ans << '\n';
    return 0;
}
