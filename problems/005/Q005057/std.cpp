#include <bits/stdc++.h>
using namespace std;
int n, q, s[1010][1010];
long long get(int x, int y)
{
    long long a = x / n, b = y / n;
    x %= n;
    y %= n;
    return a * b * s[n][n] + a * s[n][y] + b * s[x][n] + s[x][y];
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        string a;
        cin >> a;
        for (int j = 1; j <= n; ++j)
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + (a[j - 1] == '#');
    }
    while (q--)
    {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        cout << get(u, v) - get(x - 1, v) - get(u, y - 1) + get(x - 1, y - 1) << "\n";
    }
}
