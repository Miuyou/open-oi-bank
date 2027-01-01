#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long x, y, a, u, v, b;
        cin >> x >> y >> a >> u >> v >> b;
        long long d = (x - u) * (x - u) + (y - v) * (y - v);
        long long l = 0, r = 3000000000LL;
        while (l < r)
        {
            long long mid = (l + r + 1) / 2;
            if (mid * mid <= d)
                l = mid;
            else
                r = mid - 1;
        }
        long long h = l + (l * l != d);
        long long low = max({0LL, h - a - b, abs(a - b) - l}), high = l + a + b;
        cout << max(0LL, high - low + 1) << "\n";
    }
}
