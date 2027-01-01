#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, c, d;
    cin >> n >> a >> b >> c >> d;
    long long u = c - a, v = d - b, best = 0;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        x -= a, y -= b;
        if (u * y != v * x)
            continue;
        long long t = u * x + v * y;
        if (t > 0 && (!ans || t < best))
            ans = i, best = t;
    }
    cout << ans;
}
