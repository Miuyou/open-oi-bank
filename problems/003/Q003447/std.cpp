#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[1205][1205], nxt[1205][26], lst[1205][26];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = n; i; --i)
    {
        copy(nxt[i + 1], nxt[i + 1] + 26, nxt[i]);
        nxt[i][s[i - 1] - 'a'] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        copy(lst[i - 1], lst[i - 1] + 26, lst[i]);
        lst[i][s[i - 1] - 'a'] = i;
    }
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            long long ans = 0;
            for (int c = 0; c < 26; ++c)
            {
                int p = nxt[l][c], q = lst[r][c];
                if (!p || p > q)
                    continue;
                ans += p == q ? 1 : 2 + f[p + 1][q - 1];
            }
            f[l][r] = ans % mod;
        }
    }
    cout << f[1][n];
}
