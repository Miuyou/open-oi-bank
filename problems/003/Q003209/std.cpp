#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll a, b, c;
    cin >> a >> b >> c;
    ll d = a * a + b * b - 4 * c;
    ll y = 0;
    while ((y + 1) * (y + 1) <= d)
        ++y;
    int ans = 0;
    for (ll x = 0; x * x <= d; ++x)
    {
        while (x * x + y * y > d)
            --y;
        if (x * x + y * y != d)
            continue;
        if ((x - a) % 2 || (y - b) % 2)
            continue;
        ans += (x ? 2 : 1) * (y ? 2 : 1);
    }
    cout << ans << "\n";
}
