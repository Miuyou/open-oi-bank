#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long ans = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            ans = ans * a % mod;
    return ans;
}
const int M = 1000010, N = 200010;
int n, q, a[N], l[N], ans[N], mn[M], pre[M], f[M], g[M];
vector<int> v[N];
long long c[N];
void mul(int x, int y)
{
    for (; x; x -= x & -x)
        c[x] = c[x] * y % mod;
}
long long get(int x)
{
    long long t = 1;
    for (; x <= n; x += x & -x)
        t = t * c[x] % mod;
    return t;
}
int main()
{
    cin >> n >> q;
    int m = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
        c[i] = 1;
    }
    for (int i = 1, r; i <= q; ++i)
    {
        cin >> l[i] >> r;
        v[r].push_back(i);
    }
    for (int i = 2; i <= m; ++i)
        if (!mn[i])
        {
            for (int j = i; j <= m; j += i)
                mn[j] = i;
            f[i] = (i - 1) * power(i, mod - 2) % mod;
            g[i] = i * power(i - 1, mod - 2) % mod;
        }
    for (int i = 1; i <= n; ++i)
    {
        mul(i, a[i]);
        for (int x = a[i]; x > 1;)
        {
            int p = mn[x];
            if (pre[p])
                mul(pre[p], g[p]);
            pre[p] = i;
            mul(i, f[p]);
            while (x % p == 0)
                x /= p;
        }
        for (int j : v[i])
            ans[j] = get(l[j]);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
