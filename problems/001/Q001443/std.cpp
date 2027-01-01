#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int vis[N][N][4];
int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
string a[N];
int main()
{
    int n, m, x, y, d;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> x >> y >> d;
    x--;
    y--;
    int t = 0;
    while (x >= 0 && x < n && y >= 0 && y < m)
    {
        if (vis[x][y][d])
        {
            int k = vis[x][y][d] - 1;
            cout << k << " " << t - k;
            return 0;
        }
        vis[x][y][d] = t + 1;
        if (a[x][y] == 'L')
            d = (d + 3) % 4;
        else if (a[x][y] == 'R')
            d = (d + 1) % 4;
        else if (a[x][y] == 'U')
            d = (d + 2) % 4;
        else if (a[x][y] == 'E')
            d = 1;
        x += dx[d];
        y += dy[d];
        t++;
    }
    cout << t << " " << 0;
}
