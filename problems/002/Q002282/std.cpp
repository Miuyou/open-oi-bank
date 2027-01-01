#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int mod = 1000000007;
int f[N][N];
bool vis[N][N];
int dfs(int x, int y)
{
    if (x + y == 1)
        return x;
    if (vis[x][y])
        return f[x][y];
    vis[x][y] = 1;
    if (x >= 2)
        f[x][y] = dfs(x - 2, y + 1);
    if (y >= 2)
        f[x][y] = (f[x][y] + dfs(x + 1, y - 2)) % mod;
    return f[x][y];
}
int main()
{
    int r, b;
    cin >> r >> b;
    cout << dfs(r, b);
}
