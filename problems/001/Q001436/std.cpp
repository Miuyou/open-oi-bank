#include <bits/stdc++.h>
using namespace std;
void fall(vector<string> &a)
{
    int n = a.size(), m = a[0].size();
    for (int j = 0; j < m; ++j)
    {
        int p = n - 1;
        for (int i = n - 1; i >= 0; --i)
        {
            if (a[i][j] == '#')
                p = i - 1;
            else if (a[i][j] != '.')
            {
                char c = a[i][j];
                a[i][j] = '.';
                a[p--][j] = c;
            }
        }
    }
}
bool vis[65][65];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    for (string &s : a)
        cin >> s;
    int rounds = 0, total = 0;
    while (true)
    {
        fall(a);
        memset(vis, 0, sizeof(vis));
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                char c = a[i][j];
                if (c == '.' || c == '#')
                    continue;
                if (i + 2 < n && a[i + 1][j] == c && a[i + 2][j] == c)
                    vis[i][j] = vis[i + 1][j] = vis[i + 2][j] = true;
                if (j + 2 < m && a[i][j + 1] == c && a[i][j + 2] == c)
                    vis[i][j] = vis[i][j + 1] = vis[i][j + 2] = true;
            }
        }
        int cnt = 0;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (vis[i][j])
                {
                    a[i][j] = '.';
                    ++cnt;
                }
            }
        }
        if (!cnt)
            break;
        total += cnt;
        ++rounds;
    }
    cout << rounds << " " << total << "\n";
    for (string &s : a)
        cout << s << "\n";
}
