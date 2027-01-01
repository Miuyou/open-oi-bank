#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct Record
{
    int score, t, id;
    bool operator<(const Record &x) const
    {
        if (score != x.score)
            return score > x.score;
        if (t != x.t)
            return t < x.t;
        return id < x.id;
    }
} a[N], b[N], l[N], r[N];
int n, k, m;
long long f[N], g[N];
long long power(long long x, int e)
{
    long long ans = 1;
    while (e)
    {
        if (e & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        e >>= 1;
    }
    return ans;
}
long long choose(int x, int y)
{
    if (y < 0 || y > x)
        return 0;
    return f[x] * g[y] % mod * g[x - y] % mod;
}
long long countways(Record u, int s)
{
    int x = lower_bound(a + 1, a + n + 1, u) - a - 1;
    int y = lower_bound(b + 1, b + n + 1, u) - b - 1 - (1 - s);
    int cnt = y - x, need = m - 1 - x;
    return choose(cnt, need) * choose(n - 1 - cnt, k - s - need) % mod;
}
int main()
{
    cin >> n >> k >> m;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, t;
        cin >> x >> y >> t;
        a[i] = l[i] = {x, t, i};
        b[i] = r[i] = {y, t, i};
        f[i] = f[i - 1] * i % mod;
    }
    g[n] = power(f[n], mod - 2);
    for (int i = n; i >= 1; --i)
        g[i - 1] = g[i] * i % mod;
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        long long ans = (countways(l[i], 0) + countways(r[i], 1)) % mod;
        cout << ans << (i == n ? '\n' : ' ');
    }
}
