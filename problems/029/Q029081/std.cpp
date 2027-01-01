#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll a, b, c, d;

ll f(ll x)
{
    return ((a * x + b) * x + c) * x + d;
}

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        ll l, r;
        int k;
        cin >> a >> b >> c >> d >> l >> r >> k;
        if (f(l) == 0)
            r = l;
        else if (f(r) == 0)
            l = r;
        else
        {
            for (int i = 0; i < k; ++i)
            {
                ll m = (l + r) / 2, y = f(m);
                if (y == 0)
                {
                    l = r = m;
                    break;
                }
                if ((f(l) < 0) == (y < 0))
                    l = m;
                else
                    r = m;
            }
        }
        cout << l << ' ' << r << '\n';
    }
}
