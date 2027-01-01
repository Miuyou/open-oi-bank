#include <bits/stdc++.h>
using namespace std;
const int N = 230, M = 1010, mod = 998244353;
pair<int, int> a[N];
int f[2][N][M];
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
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int d = i == 1 ? 0 : a[i].first - a[i - 1].first;
        int z = i % 2;
        for (int k = 0; k <= i; ++k)
            fill(f[z][k], f[z][k] + m + 1, 0);
        for (int k = 0; k < i; ++k)
        {
            long long cost = 1LL * k * d;
            if (cost > m)
                break;
            for (int j = 0; j + cost <= m; ++j)
            {
                int s = j + cost, t = f[z ^ 1][k][j];
                f[z][k][s] = (f[z][k][s] + t) % mod;
                f[z][k + 1][s] = (f[z][k + 1][s] + t) % mod;
                if (k)
                    f[z][k - 1][s] = (f[z][k - 1][s] + 1LL * k * t) % mod;
            }
        }
    }
    cout << f[n % 2][0][m];
}
