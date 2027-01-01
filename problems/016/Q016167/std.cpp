#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1000010;
int mu[N];
ll pairs_in_line(ll s, int d)
{
    ll t = s / d;
    return t * s - d * t * (t + 1) / 2;
}
int main()
{
    int n, m;
    cin >> n >> m;
    int lim = max(n, m);
    ll ans = 0;
    mu[1] = 1;
    for (int d = 1; d <= lim; ++d)
    {
        for (int j = d + d; j <= lim; j += d)
            mu[j] -= mu[d];
        if (!mu[d])
            continue;
        ll a = 2 * pairs_in_line(n + 1, d);
        ll b = 2 * pairs_in_line(m - 1, d);
        ll cnt = a + b;
        if (m % d == 0)
            cnt += a + n + 1;
        if (n % d == 0)
            cnt += b + m - 1;
        cnt += 4LL * (n / d + 1) * ((m - 1) / d);
        ans += mu[d] * cnt;
    }
    cout << ans - 2 * (n + m) << "\n";
}
