#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mn[N];
void init()
{
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
                break;
        }
    }
}
int a[N], e[N];
long long inv[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init();
    inv[1] = 1;
    for (int i = 2; i <= m; ++i)
        inv[i] = mod - mod / i * inv[mod % i] % mod;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int t = mn[x], k = 0;
            while (x % t == 0)
            {
                x /= t;
                ++k;
            }
            e[t] = max(e[t], k);
        }
    }
    long long l = 1, ans = 0;
    for (int i = 2; i <= m; ++i)
        for (int j = 0; j < e[i]; ++j)
            l = l * i % mod;
    for (int i = 1; i <= n; ++i)
    {
        long long w;
        cin >> w;
        ans = (ans + w * inv[a[i]]) % mod;
    }
    cout << ans * l % mod;
}
