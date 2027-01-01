#include <bits/stdc++.h>
using namespace std;
map<long long, int> diff;
int main()
{
    long long n, m, b;
    int q;
    cin >> n >> q >> m >> b;
    long long cur = 0;
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        cur += r - l + 1;
        r = min(r, m);
        if (l + 2 <= r)
        {
            --diff[l + 2];
            ++diff[r + 1];
        }
    }
    diff[m + 1] += 0;
    long long ans = cur, k = 0, cnt = 1, last = 0;
    for (auto [x, d] : diff)
    {
        long long len = x - 1 - last;
        if (len)
        {
            long long now = cur + b * (b < 0 ? len : 1);
            if (now < ans)
            {
                ans = now;
                k = b < 0 ? x - 1 : last + 1;
                cnt = 0;
            }
            if (now == ans)
                cnt += b ? 1 : len;
            cur += len * b;
        }
        b += d;
        last = x - 1;
    }
    cout << ans << " " << k << " " << cnt;
}
