#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 3000;
ll cnt[M + 1];
bool bad[2 * M + 1];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
        m = max(m, x);
    }
    for (int i = 2; i * i <= 2 * m; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= 2 * m; j += i)
            bad[j] = true;
    }
    ll ans = 0, other = 0;
    for (int x = 1; x <= m; ++x)
    {
        if (!cnt[x])
            continue;
        ll d = 0;
        for (int y = 1; y <= m; ++y)
        {
            if (!bad[x + y])
                d += cnt[y];
        }
        if (!bad[2 * x])
            --d;
        ans += cnt[x] * d * (d - 1) / 2;
        if (x > 1 && !bad[x + 1])
            other += cnt[x];
    }
    ll c = cnt[1];
    ll all = c * (c - 1) * (c - 2) / 6 + c * (c - 1) / 2 * other;
    cout << ans - 3 * all;
}
