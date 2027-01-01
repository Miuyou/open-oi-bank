#include <bits/stdc++.h>
using namespace std;
const int N = 1205;
int f[N][N], d[N][N];
deque<pair<int, int>> q[N * 2];
int main()
{
    int l, r, c;
    string a, b;
    cin >> l >> r >> c >> a >> b;
    int n = a.size(), m = b.size();
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            if (a[i - 1] == b[j - 1])
                d[i][j] = d[i - 1][j - 1] + 1;
            auto &v = q[i - j + m];
            if (d[i][j] >= l)
            {
                int u = i - l, x = f[u][j - l] - u;
                while (!v.empty() && v.back().second <= x)
                    v.pop_back();
                v.push_back({u, x});
            }
            int low = i - min(r, d[i][j]);
            while (!v.empty() && v.front().first < low)
                v.pop_front();
            if (!v.empty())
                f[i][j] = max(f[i][j], v.front().second + i - c);
        }
    }
    cout << f[n][m];
}
