#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        ll x1, y1, x2, y2, u, v;
        cin >> x1 >> y1 >> x2 >> y2 >> u >> v;
        ll a = 2 * (x2 - x1), b = 2 * (y2 - y1);
        if (a == 0 && b == 0)
        {
            cout << "ALL AB\n";
            continue;
        }
        ll c = x2 * x2 + y2 * y2 - x1 * x1 - y1 * y1;
        ll g = gcd(gcd(abs(a), abs(b)), abs(c));
        a /= g;
        b /= g;
        c /= g;
        cout << a << ' ' << b << ' ' << c << ' ';
        ll t = a * u + b * v;
        if (t < c)
            cout << "A\n";
        else if (t > c)
            cout << "B\n";
        else
            cout << "AB\n";
    }
}
