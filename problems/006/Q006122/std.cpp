#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mn[N];
void init()
{
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
            mn[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= mn[i] && p[j] <= m / i; ++j)
            mn[i * p[j]] = p[j];
    }
}
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int a[N];
vector<int> v[N];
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
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int prime = mn[x], k = 0;
            while (x % prime == 0)
            {
                x /= prime;
                ++k;
            }
            v[prime].push_back(k);
        }
    }
    int ans = 0;
    long long y = 1;
    for (int i = 1; i <= cnt; ++i)
    {
        auto &e = v[p[i]];
        sort(e.begin(), e.end());
        int z = n - e.size(), t = (n - 1) / 2;
        int k = t < z ? 0 : e[t - z];
        ans += k * z;
        for (int x : e)
            ans += abs(x - k);
        y = y * power(p[i], k) % mod;
    }
    cout << ans << " " << y;
}
