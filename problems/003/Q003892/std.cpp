#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, x, y;
    cin >> n >> a >> b >> x >> y;
    long long u = x - a, v = y - b;
    int l = 0, r = 0, s = 0, t = 0;
    for (int i = 3; i <= n; ++i)
    {
        scanf("%lld%lld", &a, &b);
        long long p = a - x, q = b - y;
        long long z = u * q - v * p;
        if (z > 0)
            ++l;
        else if (z < 0)
            ++r;
        else if (u * p + v * q > 0)
            ++s;
        else
            ++t;
        x = a, y = b;
        u = p, v = q;
    }
    cout << l << " " << r << " " << s << " " << t;
}
