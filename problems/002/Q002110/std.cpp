#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], b[N];
int count_ok(int p[], int n, int x)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if ((p[i] & x) == x)
            ++ans;
    return ans;
}
long long power(long long a0, int k)
{
    long long ans = 1;
    for (; k; k >>= 1)
    {
        if (k & 1)
            ans = ans * a0 % mod;
        a0 = a0 * a0 % mod;
    }
    return ans;
}
long long choose(int n, int k)
{
    long long u = 1, v = 1;
    for (int i = 1; i <= k; ++i)
    {
        u = u * (n - i + 1) % mod;
        v = v * i % mod;
    }
    return u * power(v, mod - 2) % mod;
}
int main()
{
    int n, m, s, t, ans = 0;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    for (int j = 29; j >= 0; --j)
    {
        int x = ans | (1 << j);
        if (count_ok(a, n, x) >= s && count_ok(b, m, x) >= t)
            ans = x;
    }
    int u = count_ok(a, n, ans), v = count_ok(b, m, ans);
    cout << ans << " " << choose(u, s) * choose(v, t) % mod;
}
