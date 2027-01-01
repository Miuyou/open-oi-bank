#include <bits/stdc++.h>
using namespace std;
const int M = 50000;
const long long inf = 1LL << 60;
long long f[2][2 * M + 1];
int main()
{
    int n, t, s = 0;
    cin >> n >> t;
    f[0][M] = inf;
    for (int i = 1; i <= n; ++i)
    {
        long long c;
        int d, p = i & 1, q = p ^ 1;
        cin >> d >> c;
        int u = s + abs(d);
        fill(f[p] + M - u, f[p] + M + u + 1, inf);
        f[p][M + d] = c;
        for (int j = M - s; j <= M + s; ++j)
        {
            f[p][j] = min(f[p][j], f[q][j]);
            f[p][j + d] = min(f[p][j + d], f[q][j] + c);
        }
        s = u;
    }
    if (abs(t) > s || f[n & 1][M + t] == inf)
        cout << -1;
    else
        cout << f[n & 1][M + t];
}
