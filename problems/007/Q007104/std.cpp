#include <bits/stdc++.h>
using namespace std;
long long f[1505][1505], w[26];
int main()
{
    string s, t;
    cin >> s >> t;
    for (int c = 0; c < 26; ++c)
        cin >> w[c];
    int n = s.size(), m = t.size();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            if (s[i - 1] == t[j - 1])
                f[i][j] = max(f[i][j], f[i - 1][j - 1] + w[s[i - 1] - 'a']);
        }
    cout << f[n][m] << '\n';
}
