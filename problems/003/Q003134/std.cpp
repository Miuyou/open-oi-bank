#include <bits/stdc++.h>
using namespace std;
string a[200010];
int id[400010], r[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    vector<vector<int>> f(m + 1, vector<int>(n));
    for (int j = 0; j < m; ++j)
    {
        int k = 0;
        fill(id, id + 2 * n + 2, 0);
        for (int i = 0; i < n; ++i)
        {
            int x = f[j][i] * 2 + a[i][j] - '0';
            if (!id[x])
                id[x] = ++k;
            f[j + 1][i] = id[x];
        }
    }
    long long ans = 0;
    for (int j = m - 1; j >= 0; --j)
    {
        map<pair<int, int>, array<int, 2>> cnt;
        int k = 0;
        fill(id, id + 2 * n + 2, 0);
        for (int i = 0; i < n; ++i)
        {
            int b = a[i][j] - '0';
            auto &v = cnt[{f[j][i], r[i]}];
            ans += v[b ^ 1];
            ++v[b];
            int x = 2 * r[i] + b;
            if (!id[x])
                id[x] = ++k;
            r[i] = id[x];
        }
    }
    cout << ans << "\n";
}
