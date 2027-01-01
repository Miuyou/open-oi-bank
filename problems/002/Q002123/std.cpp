#include <bits/stdc++.h>
using namespace std;
int p[1010][1010];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            p[i][j] = x ^ p[i - 1][j] ^ p[i][j - 1] ^ p[i - 1][j - 1];
        }
    while (q--)
    {
        int x, y, u, v;
        scanf("%d%d%d%d", &x, &y, &u, &v);
        printf("%d\n", p[u][v] ^ p[x - 1][v] ^ p[u][y - 1] ^ p[x - 1][y - 1]);
    }
}
