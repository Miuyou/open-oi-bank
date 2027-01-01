#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 100010, mod = 998244353;
pair<int, int> a[N];
int f[2][M], g[2][M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int d = i == 1 ? 0 : a[i].first - a[i - 1].first;
        int k = i % 2;
        for (int j = 0; j <= m; ++j)
        {
            int t = f[k ^ 1][j];
            if (j >= d)
                t = (t + g[k ^ 1][j - d]) % mod;
            f[k][j] = g[k][j] = t;
        }
    }
    cout << f[n % 2][m];
}
