#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int cnt[1 << 16], x[N], p[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int h = min(n, m), w = max(n, m);
    vector<vector<int>> a(h, vector<int>(w));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            int v;
            scanf("%d", &v);
            if (n <= m)
                a[i][j] = v;
            else
                a[j][i] = v;
        }
    long long ans = 0;
    for (int i = 0; i < h; ++i)
    {
        fill(x, x + w, 0);
        for (int j = i; j < h; ++j)
        {
            cnt[0] = 1;
            for (int t = 0; t < w; ++t)
            {
                x[t] ^= a[j][t];
                p[t + 1] = p[t] ^ x[t];
                ans += cnt[p[t + 1] ^ k];
                ++cnt[p[t + 1]];
            }
            for (int t = 0; t <= w; ++t)
                cnt[p[t]] = 0;
        }
    }
    cout << ans;
}
