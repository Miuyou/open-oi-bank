#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, a, b, c, d;
    cin >> m >> a >> b >> c >> d;
    int p = -1, q = -1, r = -1;
    for (int x = 0; x <= m; ++x)
    {
        bool onA = a <= x && x < b;
        bool onB = c < x && x <= d;
        bool dark = !onA && !onB;
        bool u = (x <= a || x >= b) && (x <= c || x > d);
        bool v = (x < a || x >= b) && (x <= c || x >= d);
        bool w = (x < a || x >= b) || (x <= c || x > d);
        if (p == -1 && u != dark)
            p = x;
        if (q == -1 && v != dark)
            q = x;
        if (r == -1 && w != dark)
            r = x;
    }
    cout << p << ' ' << q << ' ' << r << '\n';
}
