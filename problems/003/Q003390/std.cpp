#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 9;
const int mod = 1000000007;
int dx[4][2] = {{0, 1}, {0, 1}, {1, 1}, {1, 1}};
int dy[4][2] = {{1, 0}, {1, 1}, {0, 1}, {-1, 0}};
int f[N], g[N];
char a[155][10];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int all = 1 << (m + 1);
    f[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            fill(g, g + all, 0);
            for (int s = 0; s < all; ++s)
            {
                if (!f[s])
                    continue;
                if (a[i][j] == '#' || (s & 1))
                {
                    add(g[s >> 1], f[s]);
                    continue;
                }
                for (int k = 0; k < 4; ++k)
                {
                    int t = s;
                    bool ok = true;
                    for (int h = 0; h < 2; ++h)
                    {
                        int x = i + dx[k][h], y = j + dy[k][h];
                        int b = dx[k][h] * m + dy[k][h];
                        if (x >= n || y < 0 || y >= m || a[x][y] == '#' || (t >> b & 1))
                        {
                            ok = false;
                            break;
                        }
                        t |= 1 << b;
                    }
                    if (ok)
                        add(g[t >> 1], f[s]);
                }
            }
            copy(g, g + all, f);
        }
    }
    cout << f[0];
}
