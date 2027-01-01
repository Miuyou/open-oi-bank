#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll l[N], r[N], a[N];
int s[N];
bool pass(int i, ll x)
{
    return l[i] <= x && x <= r[i];
}
int main()
{
    int n, q;
    cin >> n >> q;
    s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        ll u, v, b;
        int d;
        cin >> u >> v >> d >> b;
        if (s[i - 1] == 1)
            l[i] = u - a[i - 1], r[i] = v - a[i - 1];
        else
            l[i] = a[i - 1] - v, r[i] = a[i - 1] - u;
        if (i > 1)
        {
            l[i] = max(l[i], l[i - 1]);
            r[i] = min(r[i], r[i - 1]);
        }
        s[i] = d * s[i - 1];
        a[i] = d * a[i - 1] + b;
    }
    while (q--)
    {
        ll x, k = 0;
        cin >> x;
        if (pass(n, x))
        {
            if (s[n] == -1)
            {
                x = a[n] - x;
                if (pass(n, x))
                {
                    cout << -1 << "\n";
                    continue;
                }
                k = 1;
            }
            else
            {
                if (a[n] == 0)
                {
                    cout << -1 << "\n";
                    continue;
                }
                if (a[n] > 0)
                    k = (r[n] - x) / a[n] + 1;
                else
                    k = (x - l[n]) / (-a[n]) + 1;
                x += k * a[n];
            }
        }
        int u = 1, v = n;
        while (u < v)
        {
            int m = (u + v) / 2;
            if (pass(m, x))
                u = m + 1;
            else
                v = m;
        }
        cout << k * n + u - 1 << " " << u << " " << s[u - 1] * x + a[u - 1] << "\n";
    }
}
