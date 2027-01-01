#include <bits/stdc++.h>
using namespace std;
const int N = 32 + 5;
int n, k, a[N][N];
bool fixedge[N][N];

bool dfs(int d);

bool change(int x, int y, int d)
{
    if (fixedge[x][y])
        return false;
    fixedge[x][y] = true;
    a[x][y] ^= 1;
    bool ok = dfs(d - 1);
    a[x][y] ^= 1;
    fixedge[x][y] = false;
    return ok;
}

bool dfs(int d)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            for (int t = j + 1; t <= n; ++t)
            {
                if (a[i][j] + a[j][t] + a[i][t] != 2)
                    continue;
                if (!d)
                    return false;
                return change(i, j, d) || change(j, t, d) || change(i, t, d);
            }
        }
    }
    return true;
}

int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            char c;
            cin >> c;
            a[i][j] = (c == '1' || c == 'Y');
            fixedge[i][j] = (c == 'Y' || c == 'N');
        }
    }
    for (int d = 0; d <= k; ++d)
    {
        if (dfs(d))
        {
            cout << d << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}
