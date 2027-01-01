#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll root(ll v)
{
    ll l = 0, r = min(v, 2000000000LL);
    while (l < r)
    {
        ll mid = (l + r + 1) / 2;
        if (mid * mid <= v)
            l = mid;
        else
            r = mid - 1;
    }
    return l;
}
int main()
{
    ll a, b, l, r;
    cin >> a >> b >> l >> r;
    if (a > b)
        swap(a, b);
    l = max(l, root(b * b - a * a) + 1);
    r = min(r, root(a * a + b * b - 1));
    cout << max(0LL, r - l + 1) << "\n";
}
