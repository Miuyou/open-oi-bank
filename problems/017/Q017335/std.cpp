#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct Node
{
    int cnt, pos;
} f[2][3][30];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    int m = max(a, b);
    for (int s = 0; s < 3; ++s)
    {
        for (int j = 0; j < m; ++j)
        {
            if (j)
                f[0][s][j] = {0, j - 1};
            else if (s == 2)
                f[0][s][j] = {1, b - 1};
            else
                f[0][s][j] = {0, a - 1};
        }
    }
    for (int k = 1; k <= n; ++k)
    {
        int u = k & 1;
        for (int s = 0; s < 3; ++s)
        {
            int l = s == 2 ? 2 : 0, r = s == 0 ? 1 : 2;
            for (int j = 0; j < m; ++j)
            {
                Node x = f[u ^ 1][l][j], y = f[u ^ 1][r][x.pos];
                f[u][s][j] = {(x.cnt + y.cnt) % mod, y.pos};
            }
        }
    }
    cout << f[n & 1][0][0].cnt;
}
