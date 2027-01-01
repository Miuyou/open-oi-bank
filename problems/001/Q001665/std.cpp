#include <bits/stdc++.h>
using namespace std;
string s, t;
int n, k;
bool vis[12];
bool dfs(int u)
{
    if (u == n)
        return --k == 0;
    for (int i = 0; i < n; ++i)
    {
        if (vis[i] || (i && s[i] == s[i - 1] && !vis[i - 1]))
            continue;
        if (u && t.back() == s[i])
            continue;
        vis[i] = true;
        t += s[i];
        if (dfs(u + 1))
            return true;
        t.pop_back();
        vis[i] = false;
    }
    return false;
}
int main()
{
    cin >> s >> k;
    sort(s.begin(), s.end());
    n = s.size();
    if (dfs(0))
        cout << t;
    else
        cout << -1;
}
