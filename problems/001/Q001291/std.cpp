#include <bits/stdc++.h>
using namespace std;
string a[205], s;
int dx[] = {0, 1, 1, 1}, dy[] = {1, 0, 1, -1};
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> s;
    int k = s.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (k == 1)
            {
                ans += a[i][j] == s[0];
                continue;
            }
            for (int d = 0; d < 4; ++d)
            {
                int x = i + (k - 1) * dx[d], y = j + (k - 1) * dy[d];
                if (x >= n || y < 0 || y >= m)
                    continue;
                bool f = 1, g = 1;
                for (int t = 0; t < k; ++t)
                {
                    char c = a[i + t * dx[d]][j + t * dy[d]];
                    if (c != s[t])
                        f = 0;
                    if (c != s[k - 1 - t])
                        g = 0;
                }
                if (f || g)
                    ans++;
            }
        }
    cout << ans;
}
