#include <bits/stdc++.h>
using namespace std;
const int N = 30010;
const int mod = 1000000007;
string s[N];
int f[N], g[N];
map<string, int> id;
bool cmp(const string &x, const string &y)
{
    return x.size() < y.size();
}
int main()
{
    int n, ans = 0, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    sort(s + 1, s + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        f[i] = g[i] = 1;
        int m = s[i].size();
        for (int j = 0; j < m; ++j)
        {
            if (j && s[i][j] == s[i][j - 1])
                continue;
            string t = s[i].substr(0, j) + s[i].substr(j + 1);
            auto it = id.find(t);
            if (it == id.end())
                continue;
            int k = it->second;
            if (f[k] + 1 > f[i])
            {
                f[i] = f[k] + 1;
                g[i] = g[k];
            }
            else if (f[k] + 1 == f[i])
                g[i] = (g[i] + g[k]) % mod;
        }
        id[s[i]] = i;
        if (f[i] > ans)
        {
            ans = f[i];
            cnt = g[i];
        }
        else if (f[i] == ans)
            cnt = (cnt + g[i]) % mod;
    }
    cout << ans << " " << cnt;
}
