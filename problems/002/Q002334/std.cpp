#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int d[N][N];
char s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (s[j] == '.')
                d[i][j] = d[i - 1][j] + 1;
        }
    }
    for (int i = n; i; --i)
    {
        for (int j = 1; j <= m; ++j)
            d[i][j] = min(d[i][j], d[i + 1][j] + 1);
    }
    int r = -1, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            d[i][j] = min(d[i][j], d[i][j - 1] + 1);
        for (int j = m; j; --j)
        {
            d[i][j] = min(d[i][j], d[i][j + 1] + 1);
            if (!d[i][j])
                continue;
            int x = d[i][j] - 1;
            if (x > r)
                r = x, cnt = 0;
            if (x == r)
                ++cnt;
        }
    }
    cout << r << " " << cnt;
}
