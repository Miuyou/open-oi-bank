#include <bits/stdc++.h>
using namespace std;
map<long long, int> cnt;
long long ans[5];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    ans[0] = 1LL * n * m - k;
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        cnt[1LL * (x - 1) * m + y] = -5;
        for (int j = 0; j < 4; ++j)
        {
            int u = x + dx[j], v = y + dy[j];
            if (u < 1 || u > n || v < 1 || v > m)
                continue;
            ++cnt[1LL * (u - 1) * m + v];
        }
    }
    for (auto p : cnt)
    {
        if (p.second > 0)
        {
            ++ans[p.second];
            --ans[0];
        }
    }
    for (int i = 0; i <= 4; ++i)
        cout << ans[i] << (i == 4 ? '\n' : ' ');
}
