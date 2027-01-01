#include <bits/stdc++.h>
using namespace std;
const int N = 123;
short f[2][3][N][N][N];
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
                if (s[z - 1] == '1')
                {
                    f[0][0][x][y][z] = 1 + f[0][0][x - 1][y][z];
                    f[0][1][x][y][z] = 1 + f[0][1][x][y - 1][z];
                    f[0][2][x][y][z] = 1 + f[0][2][x][y][z - 1];
                }
        }
    long long ans = 0;
    for (int x = h; x; --x)
        for (int y = r; y; --y)
            for (int z = c; z; --z)
                if (f[0][0][x][y][z])
                {
                    f[1][0][x][y][z] = 1 + f[1][0][x + 1][y][z];
                    f[1][1][x][y][z] = 1 + f[1][1][x][y + 1][z];
                    f[1][2][x][y][z] = 1 + f[1][2][x][y][z + 1];
                    for (int i = 0; i < 2; ++i)
                        for (int j = 0; j < 2; ++j)
                            for (int k = 0; k < 2; ++k)
                                ans += min({f[i][0][x][y][z], f[j][1][x][y][z], f[k][2][x][y][z]}) - 1;
                }
    cout << ans << "\n";
}
