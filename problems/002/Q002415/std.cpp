#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long mod = 1000000007;
long long s[N][N];
int main()
{
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        string t;
        cin >> t;
        for (int j = 1; j <= m; ++j)
        {
            int x = max(0, i - a - 1), y = max(0, j - b - 1);
            if (i == 1 && j == 1)
                f = 1;
            else if (t[j - 1] == '#')
                f = 0;
            else
                f = (s[i - 1][j - 1] - s[x][j - 1] - s[i - 1][y] + s[x][y] + 2 * mod) % mod;
            s[i][j] = (s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + f + mod) % mod;
        }
    }
    cout << f;
}
