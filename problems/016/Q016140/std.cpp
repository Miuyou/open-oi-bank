#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int phi[N];
ll cnt[3][N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c, a, w;
        cin >> c >> a >> w;
        cnt[c][a] = (cnt[c][a] + w) % mod;
        m = max(m, a);
    }
    for (int i = 1; i <= m; ++i)
        phi[i] = i;
    for (int i = 2; i <= m; ++i)
    {
        if (phi[i] != i)
            continue;
        for (int j = i; j <= m; j += i)
            phi[j] -= phi[j] / i;
    }
    ll ans = 0;
    for (int d = 1; d <= m; ++d)
    {
        ll v = phi[d];
        for (int c = 0; c < 3; ++c)
        {
            ll s = 0;
            for (int j = d; j <= m; j += d)
                s += cnt[c][j];
            v = v * (s % mod) % mod;
        }
        ans = (ans + v) % mod;
    }
    cout << ans;
}
