#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int p[N][N], x[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int t = 0; t < n; ++t)
        for (int i = 1; i <= m; ++i)
            scanf("%d", &p[t][i]);
    for (int i = 1; i <= m; ++i)
        x[i] = i;
    for (int t = 0; t <= n; ++t)
        for (int i = 1; i <= m; ++i)
        {
            if (x[i] != p[t % n][i])
            {
                cout << "NO " << t << " " << i << "\n";
                return 0;
            }
            x[i] = p[1][x[i]];
        }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
        if (!cnt[i])
        {
            ++ans;
            int d = 1;
            for (int j = p[1][i]; j != i; j = p[1][j])
                ++d;
            for (int j = i; !cnt[j]; j = p[1][j])
                cnt[j] = n / d;
        }
    cout << "YES " << ans << "\n";
    for (int i = 1; i <= m; ++i)
        cout << cnt[i] << (i == m ? '\n' : ' ');
}
