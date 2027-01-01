#include <bits/stdc++.h>
using namespace std;
int c[26], b[26];
int main()
{
    int m, n = 0;
    string s;
    cin >> m >> s;
    for (int i = 0; i < m; ++i)
    {
        cin >> c[i];
        n += c[i];
    }
    for (int i = 0; i < m; ++i)
        cin >> b[i];
    int last = -1, r = 0;
    for (char ch : s)
    {
        int x = ch - 'a';
        r = x == last ? r + 1 : 1;
        last = x;
    }
    for (int i = 0; i < m; ++i)
    {
        long long cap = 1LL * b[i] * (n - c[i] + 1) - (i == last ? r : 0);
        if (c[i] > cap)
        {
            cout << -1;
            return 0;
        }
    }
    string ans;
    while (n)
    {
        int x = -1;
        for (int i = 0; i < m; ++i)
        {
            if (c[i] > 1LL * b[i] * (n - c[i]))
            {
                x = i;
                break;
            }
            if (x == -1 && c[i] && (i != last || r < b[i]))
                x = i;
        }
        ans += char('a' + x);
        r = x == last ? r + 1 : 1;
        last = x;
        --c[x];
        --n;
    }
    cout << ans;
}
