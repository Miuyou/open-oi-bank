#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, g = 0, d = 1;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        g = gcd(g, x);
    }
    bool ok = true;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d", &x);
        if (g % x)
            ok = false;
        else
            d = d / gcd(d, x) * x;
    }
    if (!ok)
    {
        puts("0");
        return 0;
    }
    int v = g / d, ans = 0;
    for (int i = 1; i <= v / i; ++i)
        if (v % i == 0)
            ans += i == v / i ? 1 : 2;
    cout << ans;
}
