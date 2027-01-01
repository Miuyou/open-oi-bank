#include <bits/stdc++.h>
using namespace std;
int n, in[26], out[26];
bool a[26][26], vis[26];
void dfs(int x)
{
    vis[x] = 1;
    for (int i = 0; i < 26; ++i)
        if (a[x][i] && !vis[i])
            dfs(i);
}
int main()
{
    cin >> n;
    int p = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int x = s.front() - 'a', y = s.back() - 'a';
        out[x]++;
        in[y]++;
        a[x][y] = a[y][x] = 1;
        p = x;
    }
    dfs(p);
    int start = -1;
    string ans;
    for (int i = 0; i < 26; ++i)
        if (in[i] + out[i])
        {
            if (!vis[i] || abs(out[i] - in[i]) > 1)
            {
                puts("NO");
                return 0;
            }
            if (out[i] > in[i])
            {
                if (start >= 0)
                {
                    puts("NO");
                    return 0;
                }
                start = i;
            }
            ans += char('a' + i);
        }
    if (start < 0)
        cout << ans;
    else
        cout << char('a' + start);
}
