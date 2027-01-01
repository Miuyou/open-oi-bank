#include <bits/stdc++.h>
using namespace std;
const int N = 510, M = 50010;
int a[N], b[N];
bool f[N][M];
int main()
{
    int n, d, s = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        s += max(a[i], b[i]);
    }
    f[n + 1][s] = true;
    for (int i = n; i; --i)
        for (int j = 0; j <= 2 * s; ++j)
        {
            if (!f[i + 1][j])
                continue;
            f[i][j + a[i]] = true;
            f[i][j - b[i]] = true;
            f[i][j + a[i] - b[i]] = true;
        }
    int r = d + s;
    if (r < 0 || r > 2 * s || !f[1][r])
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int v[3] = {a[i], -b[i], a[i] - b[i]};
        for (int j = 0; j < 3; ++j)
        {
            int x = r - v[j];
            if (x < 0 || x > 2 * s || !f[i + 1][x])
                continue;
            cout << char('A' + j);
            r = x;
            break;
        }
    }
}
