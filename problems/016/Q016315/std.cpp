#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
long long s[N][N];
void add(int a, int b, int c, int d, long long v)
{
    s[a][c] += v;
    s[b + 1][c] -= v;
    s[a][d + 1] -= v;
    s[b + 1][d + 1] += v;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int a, b, c, d;
        long long w;
        cin >> a >> b >> c >> d >> w;
        add(a, b, 1, m, w);
        add(1, n, c, d, w);
        add(a, b, c, d, -2 * w);
    }
    long long ans = LLONG_MIN;
    int cnt = 0, x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
            if (s[i][j] > ans)
            {
                ans = s[i][j];
                cnt = 1;
                x = i;
                y = j;
            }
            else if (s[i][j] == ans)
                ++cnt;
        }
    }
    cout << ans << " " << cnt << " " << x << " " << y;
}
