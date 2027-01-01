#include <bits/stdc++.h>
using namespace std;
int main()
{
    const int m = 60;
    int n;
    cin >> n;
    long long len[m] = {}, cnt[m] = {};
    for (int j = 0; j < m; ++j)
    {
        len[j] = 2;
        for (int k = 0; k < j; ++k)
            if ((1LL << k) & j)
                len[j] += len[k];
    }
    long long total = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        for (int j = 0; j < m; ++j)
            if ((x >> j) & 1)
            {
                ++cnt[j];
                total += len[j];
            }
    }
    for (int j = m - 1; j >= 0; --j)
        for (int k = 0; k < j; ++k)
            if ((1LL << k) & j)
                cnt[k] += cnt[j];
    long long best = -1;
    int ways = 0;
    for (int j = 0; j < m; ++j)
    {
        long long v = cnt[j] * (len[j] - 1);
        if (v > best)
        {
            best = v;
            ways = 0;
        }
        if (v == best)
            ++ways;
    }
    cout << total - best << " " << ways << "\n";
}
