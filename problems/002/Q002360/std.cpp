#include <bits/stdc++.h>
using namespace std;
const int N = 805;
const int M = 10005;
int w[N];
bool f[N][M], g[M], must[N];
int main()
{
    int n, c;
    cin >> n >> c;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        for (int j = 0; j <= c; ++j)
        {
            f[i][j] = f[i - 1][j] || (j >= w[i] && f[i - 1][j - w[i]]);
        }
    }
    if (!f[n][c])
    {
        cout << "Impossible";
        return 0;
    }
    g[0] = 1;
    for (int i = n; i; --i)
    {
        must[i] = 1;
        for (int j = 0; j <= c; ++j)
        {
            if (f[i - 1][j] && g[c - j])
            {
                must[i] = 0;
                break;
            }
        }
        for (int j = c; j >= w[i]; --j)
            g[j] |= g[j - w[i]];
    }
    for (int i = 1; i <= n; ++i)
        cout << must[i];
}
