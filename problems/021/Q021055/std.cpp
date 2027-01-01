#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
string f[N][4];
string add(string a, const string &b)
{
    int n = max(a.size(), b.size()), carry = 0, m = b.size();
    a.resize(n, '0');
    for (int i = 0; i < n; ++i)
    {
        int x = a[i] - '0' + carry;
        if (i < m)
            x += b[i] - '0';
        a[i] = '0' + x % 10;
        carry = x / 10;
    }
    if (carry)
        a += '1';
    return a;
}
int main()
{
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= 3; ++j)
            f[i][j] = "0";
    f[0][0] = "1";
    for (int i = 1; i <= n; ++i)
    {
        if (i < n && s[i] == 'F')
            continue;
        for (int d = 1; d <= 3 && d <= i; ++d)
        {
            bool ok = true;
            for (int j = i - d + 1; j < i; ++j)
                if (s[j] == 'M')
                    ok = false;
            if (!ok)
                continue;
            for (int c = 0; c <= 3; ++c)
                if (c != d)
                    f[i][d] = add(f[i][d], f[i - d][c]);
        }
    }
    string ans = "0";
    for (int d = 1; d <= 3; ++d)
        ans = add(ans, f[n][d]);
    reverse(ans.begin(), ans.end());
    cout << ans;
}
