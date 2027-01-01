#include <bits/stdc++.h>
using namespace std;
long long x, b, g, ans = 1;
void check(long long d)
{
    if ((d - x % d) % d <= b)
        ans = max(ans, d);
}
int main()
{
    int n;
    cin >> n >> b >> x;
    for (int i = 2; i <= n; ++i)
    {
        long long y;
        cin >> y;
        g = gcd(g, y - x);
    }
    if (!g)
    {
        cout << x + b << " " << b;
        return 0;
    }
    for (long long i = 1; i * i <= g; ++i)
        if (g % i == 0)
        {
            check(i);
            check(g / i);
        }
    cout << ans << " " << (ans - x % ans) % ans;
}
