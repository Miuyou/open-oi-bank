#include <bits/stdc++.h>
using namespace std;
const int N = 123;
bool lit[N][N][N];
short f[3][N][N][N];
bool full(int x, int y, int z, int d)
{
    for (int u : {0, d})
        for (int v : {0, d})
        {
            if (f[0][x][y + u][z + v] <= d)
                return false;
            if (f[1][x + u][y][z + v] <= d)
                return false;
            if (f[2][x + u][y + v][z] <= d)
                return false;
        }
    return true;
}
int main()
{
    int h, r, c;
    cin >> h >> r >> c;
    for (int x = 1; x <= h; ++x)
        for (int y = 1; y <= r; ++y)
        {
            string s;
            cin >> s;
            for (int z = 1; z <= c; ++z)
                lit[x][y][z] = s[z - 1] == '1';
        }
    long long ans = 0;
    for (int x = h; x; --x)
        for (int y = r; y; --y)
            for (int z = c; z; --z)
                if (lit[x][y][z])
                {
                    f[0][x][y][z] = 1 + f[0][x + 1][y][z];
                    f[1][x][y][z] = 1 + f[1][x][y + 1][z];
                    f[2][x][y][z] = 1 + f[2][x][y][z + 1];
                    int t = min({f[0][x][y][z], f[1][x][y][z], f[2][x][y][z]});
                    for (int d = 1; d < t; ++d)
                        if (full(x, y, z, d))
                            ++ans;
                }
    cout << ans << "\n";
}
