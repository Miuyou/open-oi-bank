#include <bits/stdc++.h>
using namespace std;
const int M = 25;
const long long inf = 1LL << 60;
long long f[M], g[M];
int w[M];
bool a[M][M];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    fill(f + 1, f + m + 1, -inf);
    f[s] = 0;
    while (n--)
    {
        for (int i = 1; i <= m; ++i)
            cin >> w[i];
        for (int i = 1; i <= m; ++i)
        {
            string row;
            cin >> row;
            for (int j = 1; j <= m; ++j)
                a[i][j] = i == j || row[j - 1] == '1';
        }
        for (int k = 1; k <= m; ++k)
            for (int i = 1; i <= m; ++i)
                if (a[i][k])
                    for (int j = 1; j <= m; ++j)
                        a[i][j] |= a[k][j];
        fill(g + 1, g + m + 1, -inf);
        for (int i = 1; i <= m; ++i)
            if (f[i] != -inf)
                for (int j = 1; j <= m; ++j)
                    if (a[i][j])
                        g[j] = max(g[j], f[i] + w[j]);
        copy(g + 1, g + m + 1, f + 1);
    }
    if (f[t] == -inf)
        cout << "Impossible";
    else
        cout << f[t];
}
