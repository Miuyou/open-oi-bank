#include <bits/stdc++.h>
using namespace std;
int n, m;
int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
string a[45], s;
bool check(int x, int y, int d, int t, int e)
{
    for (int i = 1; i < (int)s.size(); ++i)
    {
        int p = i <= t ? d : e;
        x += dx[p];
        y += dy[p];
        if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] != s[i])
            return false;
    }
    return true;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> s;
    int k = s.size(), ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (a[i][j] == s[0])
                for (int d = 0; d < 4; ++d)
                    for (int t = 1; t <= k - 2; ++t)
                    {
                        ans += check(i, j, d, t, (d + 1) % 4);
                        ans += check(i, j, d, t, (d + 3) % 4);
                    }
    cout << ans;
}
