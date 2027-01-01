#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 10;
const int mod = 1000000007;
char a[310][15];
int f[2][N];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    int n, m, p = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    f[0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int q = p ^ 1;
            fill(f[q], f[q] + (1 << m), 0);
            for (int s = 0; s < (1 << m); ++s)
            {
                int x = f[p][s], t = s >> 1;
                if (!x)
                    continue;
                if (a[i][j] == '#')
                {
                    if (!(s & 1))
                        add(f[q][t], x);
                }
                else if (s & 1)
                    add(f[q][t], x);
                else
                {
                    if (j + 1 < m && a[i][j + 1] == '.' && !(s & 2))
                        add(f[q][t | 1], x);
                    if (i + 1 < n && a[i + 1][j] == '.')
                        add(f[q][t | (1 << (m - 1))], x);
                }
            }
            p = q;
        }
    }
    cout << f[p][0];
}
