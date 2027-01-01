#include <bits/stdc++.h>
using namespace std;
const int N = 2510;
char a[N][N];
int f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == '0')
                continue;
            f[i][j] = min({f[i + 1][j - 1], f[i + 1][j], f[i + 1][j + 1]}) + 1;
            ans += f[i][j] - 1;
        }
    }
    cout << ans;
}
