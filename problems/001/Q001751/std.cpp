#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int d[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int x, y, u, v;
        scanf("%d%d%d%d", &x, &y, &u, &v);
        d[x][y]++;
        d[x][v + 1]--;
        d[u + 1][y]--;
        d[u + 1][v + 1]++;
    }
    int s = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
            if (d[i][j] != 1)
                continue;
            s++;
            p += 4;
            if (d[i - 1][j] == 1)
                p -= 2;
            if (d[i][j - 1] == 1)
                p -= 2;
        }
    }
    cout << s << " " << p;
}
