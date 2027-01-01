#include <bits/stdc++.h>
using namespace std;
const int N = 85;
const long long inf = 1LL << 62;
int n, m;
long long a[N][N], b[N][N], t[N][N];
void mul(long long x[][N], long long y[][N])
{
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            t[i][j] = inf;
            for (int k = 1; k <= n; ++k)
                if (x[i][k] != inf && y[k][j] != inf)
                    t[i][j] = min(t[i][j], x[i][k] + y[k][j]);
        }
    memcpy(x, t, sizeof(t));
}
int main()
{
    long long k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            a[i][j] = inf;
            b[i][j] = i == j ? 0 : inf;
        }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y >> a[x][y];
    }
    while (k)
    {
        if (k & 1)
            mul(b, a);
        mul(a, a);
        k >>= 1;
    }
    if (b[1][n] == inf)
        puts("NONE");
    else
        cout << b[1][n];
}
