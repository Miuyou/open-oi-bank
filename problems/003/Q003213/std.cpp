#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
int main()
{
    int n, id = 0, cnt = 0;
    cin >> n;
    i128 p = 0;
    ll q = 1;
    for (int i = 1; i <= n; ++i)
    {
        ll x, y, z, r, a, b, c, d;
        scanf("%lld%lld%lld%lld%lld%lld%lld%lld", &x, &y, &z, &r, &a, &b, &c, &d);
        ll s = a * x + b * y + c * z + d, t = a * a + b * b + c * c;
        i128 u = (i128)r * r * t - (i128)s * s;
        if (u <= 0)
            continue;
        if (u * q > p * t)
            p = u, q = t, id = i, cnt = 1;
        else if (u * q == p * t)
            ++cnt;
    }
    cout << id << " " << cnt << "\n";
}
