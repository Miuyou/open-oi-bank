#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], a[N], b[N];
pair<int, int> e[N * 2];
int main()
{
    int n, m;
    cin >> n >> m;
    int k = 1;
    e[1] = {0, 0};
    long long d = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> a[i] >> b[i];
        d -= a[i];
        e[++k] = {l[i], a[i]};
        e[++k] = {r[i], b[i]};
    }
    sort(e + 1, e + k + 1);
    int x = m, y = m;
    for (int i = 1; i <= k;)
    {
        int t = e[i].first;
        while (i <= k && e[i].first == t)
            d += e[i++].second;
        if (d >= 0 && x == m)
            x = t;
        if (d > 0)
        {
            y = t;
            break;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (x < l[i])
            ans += 1LL * a[i] * (l[i] - x);
        if (x > r[i])
            ans += 1LL * b[i] * (x - r[i]);
    }
    cout << ans << " " << x << " " << y - x + 1;
}
