#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, c, d;
    cin >> n >> a >> b >> c >> d;
    long long u = c - a, v = d - b;
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        long long z = u * (y - b) - v * (x - a);
        if (z > 0)
            ++l;
        if (z < 0)
            ++r;
    }
    cout << l << " " << r << " " << n - l - r;
}
