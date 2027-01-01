#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int n, m, a[N], b[N], id[N];
long long p[N], q[N], f[N], g[N];
void add(long long c[], int x, long long v)
{
    for (; x <= m; x += x & -x)
        c[x] = (c[x] + v) % mod;
}
long long sum(long long c[], int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s % mod;
}
long long calc(bool back)
{
    fill(f + 1, f + m + 1, 0);
    fill(g + 1, g + m + 1, 0);
    long long ans = 0, s = 0, t = 0;
    for (int j = 1; j <= n; ++j)
    {
        long long w = back ? q[j] : p[j - 1], v = back ? p[j - 1] : p[n - j];
        long long x = sum(f, id[j]), y = sum(g, id[j]);
        long long z = (a[j] * x - y + t - y - a[j] * (s - x)) % mod;
        ans = (ans + v * z) % mod;
        add(f, id[j], w);
        add(g, id[j], w * a[j] % mod);
        s = (s + w) % mod;
        t = (t + w * a[j]) % mod;
    }
    return ans;
}
int main()
{
    cin >> n;
    p[0] = q[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
        p[i] = p[i - 1] * 2 % mod;
        q[i] = q[i - 1] * ((mod + 1) / 2) % mod;
    }
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
        id[i] = lower_bound(b + 1, b + m + 1, a[i]) - b;
    long long ans = calc(false);
    ans += calc(true);
    cout << (ans % mod + mod) % mod;
}
