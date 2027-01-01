#include <bits/stdc++.h>
using namespace std;
const int N = 180 + 10, M = 60 + 1;
struct Rule
{
    int x, y, z;
    char d;
} a[M];
char s[2 * N];
bool f[N][N][6];

int main()
{
    int n, m;
    char S;
    cin >> n >> m >> S;
    for (int i = 1; i <= m; ++i)
    {
        char x, y, d, z;
        cin >> x >> y >> d >> z;
        a[i] = {x - 'A', y - 'A', z - 'A', d};
    }
    cin >> (s + 1);
    for (int i = 1; i <= n; ++i)
        f[i][i][s[2 * i - 1] - 'A'] = true;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int k = l; k < r; ++k)
            {
                for (int i = 1; i <= m; ++i)
                {
                    const Rule &p = a[i];
                    if (p.d == s[2 * k] && f[l][k][p.y] && f[k + 1][r][p.z])
                        f[l][r][p.x] = true;
                }
            }
        }
    }
    cout << (f[1][n][S - 'A'] ? "YES" : "NO") << "\n";
    return 0;
}
