#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[210][210];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    for (int i = 0; i <= x; ++i)
        fill(f[i], f[i] + y + 1, inf);
    f[0][0] = 0;
    while (n--)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        for (int i = x; i >= 0; --i)
            for (int j = y; j >= 0; --j)
            {
                if (i >= a)
                    f[i][j] = min(f[i][j], f[i - a][j] + c);
                if (j >= b)
                    f[i][j] = min(f[i][j], f[i][j - b] + d);
            }
    }
    cout << (f[x][y] == inf ? -1 : f[x][y]);
}
