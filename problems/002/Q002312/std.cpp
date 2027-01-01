#include <bits/stdc++.h>
using namespace std;
const int N = 305;
const long long inf = 1LL << 60;
int a[N][N], bad[N];
long long s[N];
char c[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    }
    for (int i = 1; i <= n; ++i)
        cin >> (c[i] + 1);
    long long ans = -inf;
    for (int l = 1; l <= n; ++l)
    {
        fill(s + 1, s + m + 1, 0);
        fill(bad + 1, bad + m + 1, 0);
        for (int r = l; r <= n; ++r)
        {
            long long f = 0;
            for (int j = 1; j <= m; ++j)
            {
                s[j] += a[r][j];
                if (c[r][j] == '#')
                    bad[j] = 1;
                if (bad[j])
                    f = 0;
                else
                {
                    f = max(f, 0LL) + s[j];
                    ans = max(ans, f);
                }
            }
        }
    }
    if (ans == -inf)
        cout << "Impossible";
    else
        cout << ans;
}
