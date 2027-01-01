#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
int main()
{
    ll b, h;
    int q;
    cin >> b >> h >> q;
    while (q--)
    {
        ll x;
        scanf("%lld", &x);
        ll l = 0, r = h;
        while (l < r)
        {
            ll y = (l + r + 1) / 2;
            if ((i128)h * (x * x + y * y) + (i128)(b * b - h * h) * y <= (i128)h * b * b)
                l = y;
            else
                r = y - 1;
        }
        printf("%lld\n", l);
    }
}
