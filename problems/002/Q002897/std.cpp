#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int tr[N][26], fa[N], h[N], tot;
string s[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    int p = s[1].size();
    for (int i = 2; i <= n; ++i)
    {
        int j = 0;
        while (j < p && j < (int)s[i].size() && s[i][j] == s[1][j])
            ++j;
        p = j;
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = 0;
        for (int j = p; j < (int)s[i].size(); ++j)
        {
            int &y = tr[x][s[i][j] - 'a'];
            if (!y)
            {
                y = ++tot;
                fa[y] = x;
            }
            x = y;
        }
    }
    int d = 0;
    for (int i = tot; i >= 1; --i)
    {
        int x = fa[i];
        d = max(d, h[x] + h[i] + 1);
        h[x] = max(h[x], h[i] + 1);
    }
    cout << n + 2 * tot - d;
}
