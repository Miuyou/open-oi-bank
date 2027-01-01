#include <bits/stdc++.h>
using namespace std;
long long l, r, c, a, ans;
int main()
{
    cin >> l >> r >> c >> a;
    for (long long p = 1; p <= r; p *= 10)
    {
        long long x = max({l, p, (10 * p * a + c - 1) / c});
        long long y = min({r, 10 * p - 1, (10 * p * (a + 1) - 1) / c});
        if (x <= y)
            ans += y - x + 1;
    }
    cout << ans << "\n";
}
