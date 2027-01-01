#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, d = 1, g = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        if (!d)
            continue;
        d /= gcd(d, a);
        if (d > 1000000000 / a)
            d = 0;
        else
            d *= a;
    }
    for (int i = 1; i <= m; ++i)
    {
        int b;
        scanf("%d", &b);
        g = gcd(g, b);
    }
    if (n == 1 || m == 1)
        cout << (d == g);
    else
        cout << (d && g % d == 0);
}
