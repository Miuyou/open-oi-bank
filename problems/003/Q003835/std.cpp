#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b;
    cin >> n >> a >> b;
    long long ans = 0, cnt = 0;
    for (long long l = 1, h; l <= a && l <= n; l = h + 1)
    {
        long long v = n / l;
        h = min(a, n / v);
        long long x = h * min(b, v);
        if (x > ans)
        {
            ans = x;
            cnt = 0;
        }
        if (x == ans)
            ++cnt;
    }
    cout << ans << ' ' << cnt << '\n';
}
