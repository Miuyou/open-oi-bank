#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void print(ll p, ll q, const char *kind)
{
    ll g = gcd(p, q);
    cout << ' ' << p / g << '/' << q / g << ' ' << kind;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        ll a, b, u, v, w;
        cin >> a >> b >> u >> v >> w;
        ll x = a * w, y = b * u;
        if (y > x)
        {
            cout << "0\n";
            continue;
        }
        ll d = x * x - y * y;
        ll l = 0, r = x;
        while (l < r)
        {
            ll m = (l + r + 1) / 2;
            if (m * m <= d)
                l = m;
            else
                r = m - 1;
        }
        ll h = l, z = b * v;
        if (h * h != d || z + h <= 0)
        {
            cout << "0\n";
            continue;
        }
        bool two = h > 0 && z > h;
        cout << 1 + two;
        if (two)
            print(z - h, w, "OBTUSE");
        print(z + h, w, h ? "ACUTE" : "RIGHT");
        cout << '\n';
    }
}
