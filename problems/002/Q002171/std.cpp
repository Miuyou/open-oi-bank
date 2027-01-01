#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll b, x, h;
ll count_pos(ll s)
{
    ll u = (max(0LL, x) * s + h - 1) / h;
    ll v = (max(0LL, b - x) * s + h - 1) / h;
    return max(0LL, b - u - v - s + 1);
}
int main()
{
    cin >> b >> x >> h;
    ll l = 0, r = min(b, h);
    while (l < r)
    {
        ll m = (l + r + 1) / 2;
        if (count_pos(m))
            l = m;
        else
            r = m - 1;
    }
    cout << l << " " << (l ? count_pos(l) : 0) << "\n";
}
