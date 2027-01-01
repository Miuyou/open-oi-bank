#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct info
{
    ll cnt, first;
} f[65][3][3];
bool vis[65][3][3];
string s;
info solve(int m, int x, int y)
{
    if (!m)
        return {1, 0};
    if (vis[m][x][y])
        return f[m][x][y];
    vis[m][x][y] = true;
    int z = 3 - x - y;
    char c = s[m - 1];
    info ans = {0, -1};
    if (c == '?' || c == 'A' + x)
        ans = solve(m - 1, x, z);
    if (c == '?' || c == 'A' + y)
    {
        info b = solve(m - 1, z, y);
        if (b.cnt)
        {
            if (!ans.cnt)
                ans.first = b.first + (1LL << (m - 1));
            ans.cnt += b.cnt;
        }
    }
    return f[m][x][y] = ans;
}
int main()
{
    cin >> s;
    info ans = solve(s.size(), 0, 2);
    cout << ans.cnt << " " << ans.first;
}
