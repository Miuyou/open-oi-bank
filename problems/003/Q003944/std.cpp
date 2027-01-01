#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, cnt = 0;
    long long h, x, y;
    cin >> n >> h >> x >> y;
    long long a = h - y;
    long double s = 0, ans = 0;
    for (int i = 1; i < n; ++i)
    {
        long long u, v;
        scanf("%lld%lld", &u, &v);
        long long b = h - v;
        long double w = u - x;
        if (a >= 0 && b >= 0)
            s += w * (a + b) / 2;
        else if (max(a, b) > 0)
        {
            long long d = max(a, b);
            s += w * d * d / (2 * abs(a - b));
        }
        if (b <= 0 && s > 0)
        {
            ++cnt;
            ans = max(ans, s);
            s = 0;
        }
        x = u;
        a = b;
    }
    printf("%d %.12Lf", cnt, ans);
}
