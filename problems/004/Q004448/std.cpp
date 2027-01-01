#include <bits/stdc++.h>
using namespace std;
long long sq(long long x)
{
    return x * x;
}
long long y[35], last[35], cnt[35];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> y[i];
    long long ans = LLONG_MAX, ways = 0;
    while (n--)
    {
        int r;
        long long x;
        scanf("%lld%d", &x, &r);
        for (int i = 1; i <= m; ++i)
            if (i != r && cnt[i])
            {
                long long d = sq(x - last[i]) + sq(y[r] - y[i]);
                if (d < ans)
                    ans = d, ways = cnt[i];
                else if (d == ans)
                    ways += cnt[i];
            }
        if (last[r] != x)
            last[r] = x, cnt[r] = 0;
        ++cnt[r];
    }
    cout << (ways ? ans : -1LL) << ' ' << ways << '\n';
}
