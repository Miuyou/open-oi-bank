#include <bits/stdc++.h>
using namespace std;
int low[200005][2], high[200005][2];

long long countPairs(long long t)
{
    if (t < 0)
        return 0;
    return (t + 1) * (t + 2) / 2;
}
int main()
{
    int n, m;
    long long ans = 0;
    cin >> n >> m;
    high[1][0] = high[1][1] = m;
    for (int i = 1; i <= n; ++i)
    {
        string op;
        cin >> op;
        if (op == "NO")
            continue;
        if (op == "YES")
        {
            long long x = high[i][0] - low[i][0] + 1, y = high[i][1] - low[i][1] + 1;
            long long d = 1LL * m - low[i][0] - low[i][1];
            if (x > 0 && y > 0)
            {
                ans += countPairs(d) - countPairs(d - x) - countPairs(d - y) + countPairs(d - x - y);
            }
            continue;
        }
        int a, l, r;
        cin >> a >> l >> r;
        for (int j = 0; j < 2; ++j)
        {
            low[l][j] = low[r][j] = low[i][j];
            high[l][j] = high[r][j] = high[i][j];
        }
        int k = op == "Y";
        high[l][k] = min(high[i][k], a);
        low[r][k] = max(low[i][k], a + 1);
    }
    cout << ans;
}
