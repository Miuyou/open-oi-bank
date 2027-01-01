#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
char a[N][N];
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int p[4], k = 0;
            for (int d = 0; d < 4; ++d)
            {
                int x = (i + dx[d] + n) % n, y = (j + dy[d] + m) % m;
                int id = x * m + y;
                if (id <= i * m + j || a[x][y] != a[i][j])
                    continue;
                bool flag = 1;
                for (int t = 0; t < k; ++t)
                    if (p[t] == id)
                        flag = 0;
                if (flag)
                    p[k++] = id;
            }
            ans += k;
        }
    }
    cout << ans;
}
