#include <bits/stdc++.h>
using namespace std;
const int N = 18;
bool ok[N][N];
long long f[1 << N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        ok[x - 1][y - 1] = ok[y - 1][x - 1] = 1;
    }
    int all = (1 << n) - 1;
    f[1][0] = 1;
    for (int s = 1; s < all; s += 2)
    {
        for (int x = 0; x < n; ++x)
        {
            if (!f[s][x])
                continue;
            for (int y = 1; y < n; ++y)
            {
                if ((s >> y & 1) || !ok[x][y])
                    continue;
                f[s | (1 << y)][y] += f[s][x];
            }
        }
    }
    long long ans = 0;
    for (int i = 1; i < n; ++i)
        if (ok[i][0])
            ans += f[all][i];
    cout << ans / 2;
}
