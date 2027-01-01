#include <bits/stdc++.h>
using namespace std;
int n;
long long countseat(int l, int r)
{
    l = max(l, 1);
    r = min(r, n / 2);
    if (l > r)
        return 0;
    return 2 * (r - l + 1) - (r * 2 == n);
}
int main()
{
    int q, m;
    cin >> n >> q >> m;
    long long f = 1 % m;
    for (int i = 2; i <= n - 3; ++i)
        f = f * i % m;
    while (q--)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        long long x = countseat(a, b) * countseat(c, d);
        x -= countseat(max(a, c), min(b, d));
        printf("%lld\n", x % m * f % m);
    }
}
