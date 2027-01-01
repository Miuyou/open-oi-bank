#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, m;
    cin >> a >> b >> m;
    long long ans = 0;
    for (long long l = 1, h; l <= m; l = h + 1)
    {
        long long u = a / l, v = b / l;
        h = m;
        if (u)
            h = min(h, a / u);
        if (v)
            h = min(h, b / v);
        if (u == v)
            ans += h - l + 1;
    }
    cout << ans << '\n';
}
