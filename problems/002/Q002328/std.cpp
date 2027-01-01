#include <bits/stdc++.h>
using namespace std;
const int N = 405;
int u[N][N], l[N][N];
char s[N];
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (s[j] == '0')
                continue;
            u[i][j] = u[i - 1][j] + 1;
            l[i][j] = l[i][j - 1] + 1;
            for (int k = 2; k <= min(u[i][j], l[i][j]); ++k)
            {
                if (u[i][j - k + 1] >= k && l[i - k + 1][j] >= k)
                    ++ans;
            }
        }
    }
    cout << ans;
}
