#include <bits/stdc++.h>
using namespace std;
const int N = 200010, P = 998244353;
map<int, int> cnt[N];
int d[N], b[N];
long long fac[N], inv[N];
long long power(long long x, int y)
{
    long long ans = 1;
    while (y)
    {
        if (y & 1)
            ans = ans * x % P;
        x = x * x % P;
        y >>= 1;
    }
    return ans;
}
long long need(int u, int h, int zero)
{
    long long sum = 1LL * zero * h;
    for (auto [v, f] : cnt[u])
        sum += max(0, h - f);
    return sum;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        ++d[x];
        if (y)
            ++cnt[x][y];
        else
            ++b[x];
    }
    fac[0] = 1;
    for (int i = 1; i <= m; ++i)
        fac[i] = fac[i - 1] * i % P;
    inv[m] = power(fac[m], P - 2);
    for (int i = m; i; --i)
        inv[i - 1] = inv[i] * i % P;
    long long ans = 1;
    for (int u = 1; u <= n; ++u)
    {
        if (!b[u])
            continue;
        int zero = m - cnt[u].size();
        int l = 0, r = d[u];
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (need(u, mid, zero) <= b[u])
                l = mid;
            else
                r = mid - 1;
        }
        int s = zero;
        for (auto [v, f] : cnt[u])
            if (f <= l)
                ++s;
        int t = b[u] - need(u, l, zero);
        ans = ans * fac[s] % P * inv[t] % P * inv[s - t] % P;
    }
    cout << ans;
}
