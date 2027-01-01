#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N];
vector<long long> f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
    {
        f[i].resize(m + 1);
        for (int j = 1; j <= m; ++j)
            cin >> f[i][j];
    }
    for (int y = n; y > 1; --y)
    {
        for (int j = 2; j <= m; ++j)
            f[y][j] = min(f[y][j], f[y][j - 1] + w[y]);
        for (int j = m - 1; j >= 1; --j)
            f[y][j] = min(f[y][j], f[y][j + 1] + w[y]);
        for (int j = 1; j <= m; ++j)
            f[p[y]][j] += f[y][j];
    }
    cout << *min_element(f[1].begin() + 1, f[1].end());
}
