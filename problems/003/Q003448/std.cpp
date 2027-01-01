#include <bits/stdc++.h>
using namespace std;
int f[185][185][185], m;
void add(int &x, long long v)
{
    x = (x + v) % m;
}
int main()
{
    int n, h;
    cin >> n >> h >> m;
    f[0][0][0] = 1 % m;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= i; ++j)
        {
            for (int k = max(0, i - h); k <= j; ++k)
            {
                long long v = f[i][j][k];
                if (i < n && i - k < h)
                    add(f[i + 1][j][k], v * (n - i));
                if (j < i)
                    add(f[i][j + 1][k], v * (i - j));
                if (k < j)
                    add(f[i][j][k + 1], v * (j - k));
            }
        }
    }
    cout << f[n][n][n];
}
