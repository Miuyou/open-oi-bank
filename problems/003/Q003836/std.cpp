#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, k;
    cin >> n >> m >> k;
    long long ans = 0;
    for (long long l = 1, h; l <= m; l = h + 1)
    {
        long long v = n / l;
        if (v == 0)
        {
            ans += m - l + 1;
            break;
        }
        h = n / v;
        if (min(m, h - k) >= l)
            ans += min(m, h - k) - l + 1;
    }
    cout << ans << '\n';
}
