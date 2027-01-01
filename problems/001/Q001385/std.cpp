#include <bits/stdc++.h>
using namespace std;
int ways(int i, int h, int n)
{
    return min(i, n - h + 1) - max(1, i - h + 1) + 1;
}
int main()
{
    int n, m, h, w;
    long long ans = 0;
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            ans += 1LL * x * ways(i, h, n) * ways(j, w, m);
        }
    cout << ans;
}
