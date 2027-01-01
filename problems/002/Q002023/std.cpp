#include <bits/stdc++.h>
using namespace std;
long long cnt[3010];
long long pairCnt(long long x)
{
    return x * (x - 1) / 2;
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++cnt[(x % m + m) % m];
    }
    long long ans = 0;
    for (int a = 0; a < m; ++a)
    {
        for (int b = a; b < m; ++b)
        {
            int c = (t - a - b + 2 * m) % m;
            if (c < b)
                continue;
            if (a == c)
                ans += cnt[a] * (cnt[a] - 1) * (cnt[a] - 2) / 6;
            else if (a == b)
                ans += pairCnt(cnt[a]) * cnt[c];
            else if (b == c)
                ans += cnt[a] * pairCnt(cnt[b]);
            else
                ans += cnt[a] * cnt[b] * cnt[c];
        }
    }
    cout << ans;
}
