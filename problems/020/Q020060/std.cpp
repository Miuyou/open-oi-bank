#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int p[N];
ll a[N], b[N], x[N], f[N], sum[N], sx[N];
ll line(ll u, ll w, ll t)
{
    return u * u + w - 2 * u * t;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> p[i];
        f[i] = line(a[p[i]], b[p[i]], x[i]);
        sum[i] = sum[i - 1] + f[i];
        sx[i] = sx[i - 1] + x[i];
    }
    while (q--)
    {
        ll u, w;
        cin >> u >> w;
        int l = 0, r = m;
        while (l < r)
        {
            int h = (l + r + 1) / 2;
            if (a[p[h]] <= u)
                l = h;
            else
                r = h - 1;
        }
        int k = l;
        l = 1;
        r = k + 1;
        while (l < r)
        {
            int h = (l + r) / 2;
            if (f[h] > line(u, w, x[h]))
                r = h;
            else
                l = h + 1;
        }
        int from = l;
        l = k;
        r = m;
        while (l < r)
        {
            int h = (l + r + 1) / 2;
            if (f[h] > line(u, w, x[h]))
                l = h;
            else
                r = h - 1;
        }
        int len = l - from + 1;
        ll saved = sum[l] - sum[from - 1] - len * (u * u + w) + 2 * u * (sx[l] - sx[from - 1]);
        cout << len << " " << saved << "\n";
    }
}
