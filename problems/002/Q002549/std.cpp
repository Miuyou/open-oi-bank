#include <bits/stdc++.h>
using namespace std;
int n, k;
string s[9], ans;
bool dfs(array<int, 8> p, int rest)
{
    int a[3] = {};
    for (int i = 0; i < n; ++i)
    {
        int b[3] = {};
        for (int j = p[i]; j < (int)s[i].size(); ++j)
            ++b[s[i][j] - 'a'];
        for (int j = 0; j < 3; ++j)
            a[j] = max(a[j], b[j]);
    }
    int h = a[0] + a[1] + a[2];
    if (!h)
        return true;
    if (h > rest)
        return false;
    for (char c = 'a'; c <= 'c'; ++c)
    {
        auto b = p;
        for (int i = 0; i < n; ++i)
            if (b[i] < (int)s[i].size() && s[i][b[i]] == c)
                ++b[i];
        if (b == p)
            continue;
        ans += c;
        if (dfs(b, rest - 1))
            return true;
        ans.pop_back();
    }
    return false;
}
int main()
{
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
        cin >> s[i];
    for (int i = 1; i <= k; ++i)
        if (dfs({}, i))
        {
            cout << ans;
            return 0;
        }
    cout << -1;
}
