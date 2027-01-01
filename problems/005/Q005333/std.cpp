#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int n, m, a[N][N], in[N], out[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = 1;
        in[y]++;
        out[x]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        int ans = 0;
        for (int j = 1; j <= n; ++j)
            if (i != j && !a[i][j])
            {
                int cnt = 0;
                for (int k = 1; k <= n && cnt < 2; ++k)
                    cnt += a[i][k] & a[k][j];
                if (cnt == 2)
                    ans++;
            }
        cout << in[i] << " " << out[i] << " " << ans << "\n";
    }
}
