#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], g[N];
int main()
{
    int n;
    long long u, d = 1;
    cin >> n >> u;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &g[i]);
    for (int i = 1; i <= n; ++i)
    {
        d /= gcd(d, g[i]);
        if (d > u / g[i])
        {
            puts("-1");
            return 0;
        }
        d *= g[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (gcd(d, a[i]) != g[i])
        {
            puts("-1");
            return 0;
        }
    }
    cout << d;
}
