#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
int n, m, q, f[31][N], s[31][N];
int find(int t, int x)
{
    if (f[t][x] == x)
        return x;
    return f[t][x] = find(t, f[t][x]);
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= 30; ++i)
        for (int j = 1; j <= n; ++j)
        {
            f[i][j] = j;
            s[i][j] = 1;
        }
    while (m--)
    {
        int x, y, t;
        cin >> x >> y >> t;
        x = find(t, x);
        y = find(t, y);
        if (x == y)
            continue;
        if (s[t][x] < s[t][y])
            swap(x, y);
        f[t][y] = x;
        s[t][x] += s[t][y];
    }
    while (q--)
    {
        int x, y, ans = 0;
        cin >> x >> y;
        for (int i = 1; i <= 30; ++i)
            ans += find(i, x) == find(i, y);
        cout << ans << "\n";
    }
}
