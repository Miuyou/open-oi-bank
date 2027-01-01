#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int n;
ll m, s, r[N], h[N], x[N];
bool check(ll t)
{
    ll low = 0, high = 0;
    for (int i = 1; i <= n; ++i)
    {
        x[i] = r[i];
        if (t > r[i])
            x[i] += (t - r[i] + m - 1) / m * m;
        if (x[i] > h[i])
            return false;
        low += x[i];
        high += h[i];
    }
    return low <= s && s <= high && (s - low) % m == 0;
}
int main()
{
    cin >> n >> m >> s;
    ll l = 0, u = 1000000000;
    for (int i = 1; i <= n; ++i)
    {
        ll b;
        cin >> r[i] >> b;
        if (b < r[i])
        {
            cout << -1;
            return 0;
        }
        h[i] = r[i] + (b - r[i]) / m * m;
        u = min(u, h[i]);
    }
    if (!check(0))
    {
        cout << -1;
        return 0;
    }
    while (l < u)
    {
        ll mid = (l + u + 1) / 2;
        if (check(mid))
            l = mid;
        else
            u = mid - 1;
    }
    check(l);
    for (int i = 1; i <= n; ++i)
        s -= x[i];
    for (int i = n; i >= 1; --i)
    {
        ll y = min(s, h[i] - x[i]);
        x[i] += y;
        s -= y;
    }
    cout << l << "\n";
    for (int i = 1; i <= n; ++i)
        cout << x[i] << " ";
}
