#include <bits/stdc++.h>
using namespace std;
long long l, r, a, b, c, d, e, f, g, h, A, B, C, D;

int check(long long p, long long q)
{
    if (p % q)
        return 0;
    long long x = p / q;
    return l <= x && x <= r && c * x + d != 0 && C * x + D != 0;
}

int main()
{
    cin >> l >> r >> a >> b >> c >> d >> e >> f >> g >> h;
    A = e * a + f * c;
    B = e * b + f * d;
    C = g * a + h * c;
    D = g * b + h * d;
    long long t = D - A, ans = 0;
    if ((!c && !d) || (!C && !D))
    {
        cout << 0;
        return 0;
    }
    if (!C)
    {
        if (t)
            ans = check(B, t);
        else if (!B)
        {
            ans = r - l + 1;
            if (c && d % c == 0 && l <= -d / c && -d / c <= r)
                --ans;
        }
    }
    else
    {
        long long delta = t * t + 4 * C * B;
        if (delta >= 0)
        {
            long long lo = 0, hi = 6000000;
            while (lo < hi)
            {
                long long mid = (lo + hi) / 2;
                if (mid * mid < delta)
                    lo = mid + 1;
                else
                    hi = mid;
            }
            if (lo * lo == delta)
            {
                ans = check(-t + lo, 2 * C);
                if (lo)
                    ans += check(-t - lo, 2 * C);
            }
        }
    }
    cout << ans;
}
