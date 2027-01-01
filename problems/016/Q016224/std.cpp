#include <bits/stdc++.h>
using namespace std;
long long sum(long long x)
{
    long long l = 0, r = 1000000;
    while (l < r)
    {
        long long m = (l + r + 1) / 2;
        if (m * m <= x)
            l = m;
        else
            r = m - 1;
    }
    long long k = l, h = k + 1, t = x - k * k;
    long long s = k * (k + 1) * (2 * k + 1) / 6;
    if (t <= h)
        return s + t * (t + 1) / 2;
    long long b = 2 * h - 1 - t;
    return s + h * h - b * (b + 1) / 2;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        cout << sum(r) - sum(l - 1) << "\n";
    }
}
