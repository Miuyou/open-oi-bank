#include <bits/stdc++.h>
using namespace std;
const int N = 130;
int a[N][N], f[N][N];
bool ok[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    int g = gcd(a[1][1], a[n][m]);
    vector<int> d;
    for (int i = 1; i * i <= g; ++i)
        if (g % i == 0)
        {
            d.push_back(i);
            if (i * i != g)
                d.push_back(g / i);
        }
    sort(d.rbegin(), d.rend());
    ok[0][1] = 1;
    f[0][1] = 1;
    for (int x : d)
    {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
            {
                ok[i][j] = a[i][j] % x == 0 && (ok[i - 1][j] || ok[i][j - 1]);
                f[i][j] = ok[i][j] ? (f[i - 1][j] + f[i][j - 1]) % 998244353 : 0;
            }
        if (ok[n][m])
        {
            cout << x << " " << f[n][m];
            break;
        }
    }
}
