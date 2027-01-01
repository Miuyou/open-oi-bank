#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n;
    ll x, t = 0;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        ll a, b, c, h;
        cin >> a >> b >> c >> h;
        if (x < a)
            continue;
        ll p = (x - a) / (a - b) + 1, q = (h - 1) / c + 1;
        ll k = min(p, q);
        t += k;
        x -= (k - 1) * (a - b) + a;
        if (!x)
        {
            cout << i << " " << t << " " << x;
            return 0;
        }
        if (k < q)
            x += b;
    }
    cout << 0 << " " << t << " " << x;
}
