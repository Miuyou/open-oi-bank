#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, m;
    string s;
    cin >> n >> k >> m >> s;
    string t(k, '?');
    for (int i = 0; i < n; ++i)
    {
        if (s[i] == '?')
            continue;
        char &c = t[i % k];
        if (c != '?' && c != s[i])
        {
            cout << -1;
            return 0;
        }
        c = s[i];
    }
    m -= count(t.begin(), t.end(), '1');
    for (int i = k - 1; i >= 0; --i)
        if (t[i] == '?')
        {
            t[i] = m > 0 ? '1' : '0';
            if (m > 0)
                m--;
        }
    if (m)
        cout << -1;
    else
        for (int i = 0; i < n; ++i)
            cout << t[i % k];
}
