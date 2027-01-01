#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], w[N], f[N][3][81], g[81];
vector<int> v[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int x = n; x >= 1; --x)
    {
        for (int c = 0; c < 3; ++c)
        {
            if (a[x] == c)
                fill(f[x][c], f[x][c] + k + 1, w[x]);
            for (int y : v[x])
            {
                for (int j = 0; j <= k; ++j)
                {
                    g[j] = 0;
                    for (int t = 0; t <= j; ++t)
                    {
                        int z = f[y][c][t];
                        if (t)
                            z = max(z, f[y][(c + 1) % 3][t - 1]);
                        g[j] = max(g[j], f[x][c][j - t] + z);
                    }
                }
                copy(g, g + k + 1, f[x][c]);
            }
        }
    }
    cout << f[1][0][k];
}
