#include <bits/stdc++.h>
using namespace std;
const int N = 120 + 5, M = 60 + 5;
char s[N];
int w[N], score[M], f[N][N][M];
int get(int l, int r)
{
    if (l > r)
        return 0;
    return f[l][r][w[l]];
}
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    for (int i = 2; i <= n; ++i)
        cin >> w[i];
    for (int x = 1; x <= m; ++x)
    {
        if (x == m)
            score[x] = 3;
        else if (2 * x >= m)
            score[x] = 1;
    }
    for (int l = n; l >= 1; --l)
    {
        for (int r = l; r <= n; ++r)
        {
            for (int x = 1; x <= m; ++x)
            {
                int best = score[x] + get(l + 1, r);
                for (int k = l + 1; k <= r; ++k)
                {
                    if (s[k] != s[l] || x + w[k] > m)
                        continue;
                    best = max(best, get(l + 1, k - 1) + f[k][r][x + w[k]]);
                }
                f[l][r][x] = best;
            }
        }
    }
    for (int x = 1; x <= m; ++x)
    {
        if (x > 1)
            cout << " ";
        cout << f[1][n][x];
    }
    cout << "\n";
}
