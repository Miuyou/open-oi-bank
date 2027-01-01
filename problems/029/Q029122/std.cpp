#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 5;
const long long inf = 1LL << 60;
long long x[N], y[N], f[N][N], ans[N];

long long cost(int i, int j)
{
    long long dx = x[i] - x[j], dy = y[i] - y[j];
    return dx * dx + dy * dy;
}

int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];

    for (int i = 1; i < n; ++i)
    {
        fill(f[i] + 1, f[i] + n, inf);
        ans[i] = inf;
    }
    f[1][1] = 0;
    for (int i = 1; i < n; ++i)
        for (int j = 1; j < n; ++j)
        {
            if (f[i][j] == inf)
                continue;
            int t = max(i, j) + 1;
            long long ca = a * cost(i, t), cb = b * cost(j, t);
            if (t == n)
                ans[i] = min(ans[i], f[i][j] + ca + cb);
            else
            {
                f[t][j] = min(f[t][j], f[i][j] + ca);
                f[i][t] = min(f[i][t], f[i][j] + cb);
            }
        }

    for (int i = 1; i < n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
    cout << "\n";
}
