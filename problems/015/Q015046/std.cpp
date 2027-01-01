#include <bits/stdc++.h>
using namespace std;
int f[200010][26];
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    for (int i = 1; i <= n; ++i)
    {
        copy(f[i - 1], f[i - 1] + 26, f[i]);
        ++f[i][s[i - 1] - 'a'];
    }
    while (q--)
    {
        int l, r, b;
        cin >> l >> r >> b;
        int ans = (r - l + b) / b;
        for (int c = 0; c < 26; ++c)
            ans = max(ans, f[r][c] - f[l - 1][c]);
        cout << ans << "\n";
    }
}
