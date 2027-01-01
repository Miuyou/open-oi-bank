#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, l, r, h;
    cin >> n >> l >> r >> h;
    ll cnt = 0, sum = 0;
    while (l <= r)
    {
        ll q = n / l;
        if (q == 0)
        {
            if (n <= h)
            {
                cnt += r - l + 1;
                sum += (r - l + 1) * n;
            }
            break;
        }
        ll u = min(r, n / q);
        ll a = max(l, (n - h + q - 1) / q);
        if (a <= u)
        {
            ll k = u - a + 1;
            cnt += k;
            sum += (n - q * a + n - q * u) * k / 2;
        }
        l = u + 1;
    }
    cout << cnt << " " << sum;
}
