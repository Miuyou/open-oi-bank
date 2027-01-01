#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
long long s[N][N], b;
bool check(int i, int j, int k)
{
    return s[i][j] - s[i - k][j] - s[i][j - k] + s[i - k][j - k] <= b;
}
int main()
{
    int n, m, d = 0;
    cin >> n >> m >> b;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + x;
            if (i > d && j > d && check(i, j, d + 1))
                d++;
        }
    }
    int ans = 0;
    if (d)
    {
        for (int i = d; i <= n; ++i)
        {
            for (int j = d; j <= m; ++j)
            {
                if (check(i, j, d))
                    ans++;
            }
        }
    }
    cout << d << " " << ans;
}
