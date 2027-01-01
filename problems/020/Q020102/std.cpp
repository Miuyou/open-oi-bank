#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    int len = m + 1 + n;
    vector<vector<int>> a(n, vector<int>(len));
    vector<int> b(n);
    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s >> b[i];
        for (int j = 0; j < m; ++j)
            a[i][j] = s[j] - '0';
        a[i][m] = b[i];
        a[i][m + 1 + i] = 1;
    }
    int r = 0;
    for (int j = 0; j < m && r < n; ++j)
    {
        int u = r;
        while (u < n && !a[u][j])
            ++u;
        if (u == n)
            continue;
        swap(a[u], a[r]);
        if (a[r][j] == 2)
            for (int k = j; k < len; ++k)
                a[r][k] = 2 * a[r][k] % 3;
        for (int i = r + 1; i < n; ++i)
        {
            int t = a[i][j];
            if (!t)
                continue;
            for (int k = j; k < len; ++k)
                a[i][k] = (a[i][k] + 6 - t * a[r][k]) % 3;
        }
        ++r;
    }
    for (int i = 0; i < n; ++i)
    {
        string ans;
        for (int t = 0; t < 3; ++t)
        {
            if (t == b[i])
                continue;
            bool ok = true;
            for (int j = r; j < n; ++j)
                if ((a[j][m] + (t - b[i]) * a[j][m + 1 + i]) % 3 != 0)
                    ok = false;
            if (ok)
                ans += '0' + t;
        }
        cout << (ans.empty() ? "-" : ans) << "\n";
    }
}
