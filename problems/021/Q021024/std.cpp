#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, x[N], y[N], v[N];
long long pre[N];
long long count(long long s)
{
    int u = m;
    long long c = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (u && 1LL * x[i] * y[u] >= s)
            --u;
        if (u < v[i])
            c += v[i] - u;
    }
    return c;
}
int main()
{
    int p;
    long long k;
    cin >> n >> m >> p >> k;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int j = 1; j <= m; ++j)
    {
        cin >> y[j];
        pre[j] = pre[j - 1] + y[j];
    }
    long long tot = 0;
    int t = m;
    for (int i = 1; i <= n; ++i)
    {
        while (t && x[i] + y[t] > p)
            --t;
        v[i] = t;
        tot += t;
    }
    if (tot < k)
    {
        cout << -1;
        return 0;
    }
    long long l = 1, r = 1LL * x[n] * y[m];
    while (l < r)
    {
        long long mid = (l + r + 1) / 2;
        if (count(mid) >= k)
            l = mid;
        else
            r = mid - 1;
    }
    long long c = 0, ans = 0;
    int u = m;
    for (int i = 1; i <= n; ++i)
    {
        while (u && 1LL * x[i] * y[u] > l)
            --u;
        if (u < v[i])
        {
            c += v[i] - u;
            ans += x[i] * (pre[v[i]] - pre[u]);
        }
    }
    cout << ans + (k - c) * l;
}
