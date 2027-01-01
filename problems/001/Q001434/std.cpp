#include <bits/stdc++.h>
using namespace std;
int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1}, p[] = {0, 1, 2, 3};
int n, m, sx, sy;
string a[105], s;
bool check()
{
    int x = sx, y = sy;
    for (char c : s)
    {
        int k = p[c - 'A'];
        x += dx[k];
        y += dy[k];
        if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#')
            return 0;
        if (a[x][y] == 'T')
            return 1;
    }
    return 0;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] == 'S')
            {
                sx = i;
                sy = j;
            }
    }
    cin >> s;
    int ans = 0;
    do
    {
        if (check())
            ans++;
    } while (next_permutation(p, p + 4));
    cout << ans;
}
