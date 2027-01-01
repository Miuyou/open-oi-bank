#include <bits/stdc++.h>
using namespace std;
const int N = 36;
const long long inf = 1LL << 60;
long long f[N][N][N][N], s[N][N];
int x[N], y[N], w[N];
vector<int> a, b;
long long sum(int l, int r, int u, int v)
{
    return s[r][v] - s[l - 1][v] - s[r][u - 1] + s[l - 1][u - 1];
}
int main()
{
    int n, h, m, A, B;
    cin >> n >> h >> m >> A >> B;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        a.push_back(x[i]);
        b.push_back(y[i]);
    }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    h = a.size();
    m = b.size();
    for (int i = 1; i <= n; ++i)
    {
        int r = lower_bound(a.begin(), a.end(), x[i]) - a.begin() + 1;
        int c = lower_bound(b.begin(), b.end(), y[i]) - b.begin() + 1;
        s[r][c] += w[i];
    }
    for (int i = 1; i <= h; ++i)
        for (int j = 1; j <= m; ++j)
            s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
    for (int d = 1; d <= h; ++d)
        for (int e = 1; e <= m; ++e)
            for (int l = 1, r = d; r <= h; ++l, ++r)
                for (int u = 1, v = e; v <= m; ++u, ++v)
                {
                    long long t = sum(l, r, u, v), ans = inf;
                    for (int k = l; k < r; ++k)
                    {
                        long long z = sum(l, k, u, v);
                        if (z && z < t)
                            ans = min(ans, f[l][k][u][v] + f[k + 1][r][u][v] + A * abs(t - 2 * z));
                    }
                    for (int k = u; k < v; ++k)
                    {
                        long long z = sum(l, r, u, k);
                        if (z && z < t)
                            ans = min(ans, f[l][r][u][k] + f[l][r][k + 1][v] + B * abs(t - 2 * z));
                    }
                    if (ans != inf)
                        f[l][r][u][v] = ans;
                }
    cout << f[1][h][1][m];
}
