#include <bits/stdc++.h>
using namespace std;
string a[405];
int dx[] = {1, -1, 0, 0, 1, -1, 1, -1};
int dy[] = {0, 0, 1, -1, 1, -1, -1, 1};
int n, m;
int work(int p)
{
    int ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == '.')
                continue;
            for (int k = 1;; ++k)
            {
                bool ok = 1;
                for (int d = p; d < p + 4; ++d)
                {
                    int x = i + k * dx[d], y = j + k * dy[d];
                    if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '.')
                    {
                        ok = 0;
                        break;
                    }
                }
                if (!ok)
                    break;
                ans++;
            }
        }
    return ans;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cout << work(0) << " " << work(4);
}
