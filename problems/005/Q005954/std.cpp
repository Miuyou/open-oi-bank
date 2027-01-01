#include <bits/stdc++.h>
using namespace std;
bool f[1000010], g[1000010];
int main()
{
    long long l, r;
    cin >> l >> r;
    int m = sqrt(r);
    while (1LL * (m + 1) * (m + 1) <= r)
        ++m;
    for (long long i = 2; i * i <= r; ++i)
        if (!f[i])
        {
            for (long long j = i * i; j <= m; j += i)
                f[j] = 1;
            for (long long j = max(i * i, (l + i - 1) / i * i); j <= r; j += i)
                g[j - l] = 1;
        }
    int cnt = 0, pre = 0, ans = 0;
    for (int i = 0; i <= r - l; ++i)
        if (l + i >= 2 && !g[i])
        {
            if (cnt)
                ans = max(ans, i - pre);
            pre = i;
            ++cnt;
        }
    cout << cnt << " " << ans;
}
