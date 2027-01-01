#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int cnt[N], base[N];
int main()
{
    int n, m = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
        m = max(m, x);
    }
    base[1] = 1;
    for (int b = 2; b <= m; ++b)
    {
        if (base[b])
            continue;
        for (ll x = b; x <= m; x *= b)
            base[x] = b;
    }
    for (int x = 2; x <= m; ++x)
    {
        if (base[x] != x)
        {
            cnt[base[x]] += cnt[x];
            cnt[x] = 0;
        }
    }
    int ans = 0;
    ll ways = 1;
    for (int x = 1; x <= m; ++x)
    {
        if (!cnt[x])
            continue;
        ++ans;
        ways = ways * cnt[x] % mod;
    }
    cout << ans << " " << ways;
}
