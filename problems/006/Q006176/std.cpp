#include <bits/stdc++.h>
using namespace std;
long long n, f[65];
bool check(long long x, int k)
{
    long long t = 1;
    for (int i = 1; i <= k; ++i)
    {
        if (t > n / x)
            return 0;
        t *= x;
    }
    return 1;
}
int main()
{
    cin >> n;
    long long ans = 0;
    for (int k = 59; k >= 2; --k)
    {
        long long l = 1, r = min(n, 1000000000LL);
        while (l < r)
        {
            long long mid = (l + r + 1) / 2;
            if (check(mid, k))
                l = mid;
            else
                r = mid - 1;
        }
        f[k] = l - 1;
        for (int j = k * 2; j <= 59; j += k)
            f[k] -= f[j];
        ans += f[k];
    }
    cout << ans;
}
