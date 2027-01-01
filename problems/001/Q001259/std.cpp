#include <bits/stdc++.h>
using namespace std;
const int N = 60 + 10;
int a[N][N], b[N][N];
bool check(int n, int m, int mask)
{
    for (int j = 1; j <= m; ++j)
        b[1][j] = mask >> (j - 1) & 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x = a[i][j] - b[i - 1][j] - b[i][j - 1] - b[i][j + 1];
            if (x < 0 || x > 1 || (i == n && x))
                return false;
            b[i + 1][j] = x;
        }
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            if (n >= m)
                a[i][j] = x;
            else
                a[j][i] = x;
        }
    }
    if (n < m)
        swap(n, m);
    int ans = 0;
    for (int mask = 0; mask < (1 << m); ++mask)
        ans += check(n, m, mask);
    cout << ans;
}
