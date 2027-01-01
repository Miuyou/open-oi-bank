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
pair<int, int> a[1000010];
int main()
{
    int n, k, t, m = 0;
    cin >> n >> k >> t;
    init(n);
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        if (r - l + 1 < t)
            continue;
        a[++m] = {l, 1};
        a[++m] = {r - t + 2, -1};
    }
    sort(a + 1, a + m + 1);
    long long cnt = 0, ans = 0;
    int c = 0;
    for (int i = 1; i <= m; ++i)
    {
        if (a[i].second > 0)
            cnt = (cnt + C(c, k - 1)) % mod;
        c += a[i].second;
        if (i < m)
            ans = (ans + C(c, k) * (a[i + 1].first - a[i].first)) % mod;
    }
    cout << cnt << " " << ans << "\n";
}
