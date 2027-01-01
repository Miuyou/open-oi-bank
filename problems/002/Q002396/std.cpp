#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
long long f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> f[i][j];
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            if (i < n && j < m)
                f[i][j] += max(f[i + 1][j], f[i][j + 1]);
            else if (i < n)
                f[i][j] += f[i + 1][j];
            else if (j < m)
                f[i][j] += f[i][j + 1];
        }
    }
    cout << f[1][1] << "\n";
    if (n == 1 && m == 1)
        cout << "-";
    int x = 1, y = 1;
    while (x < n || y < m)
    {
        if (y == m || (x < n && f[x + 1][y] >= f[x][y + 1]))
        {
            cout << "D";
            x++;
        }
        else
        {
            cout << "R";
            y++;
        }
    }
}
