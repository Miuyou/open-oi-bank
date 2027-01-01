#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int d = 1, cnt = 0;
    for (long long x = n; x >= 10; x /= 10)
        ++d;
    long long ans = -1;
    for (long long x = max(0LL, n - 9 * d); x <= n; ++x)
    {
        int sum = 0;
        for (long long y = x; y; y /= 10)
            sum += y % 10;
        if (x + sum == n)
        {
            if (!cnt)
                ans = x;
            ++cnt;
        }
    }
    cout << cnt << ' ' << ans;
}
