#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        ll x, a, b, k;
        cin >> x >> a >> b >> k;
        ll cnt[2] = {};
        while (k > 0)
        {
            ll u = a - x % a, v = b - x % b;
            ll d = min(u, v);
            if (k < d)
            {
                x += k;
                break;
            }
            int t = u > v;
            ll y = (x + d) / (t ? b : a);
            if (y == x)
            {
                cnt[t] += k / d;
                x += k % d;
                break;
            }
            ++cnt[t];
            k -= d;
            x = y;
        }
        cout << x << " " << cnt[0] << " " << cnt[1] << "\n";
    }
}
