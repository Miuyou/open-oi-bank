#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, c;
    int k;
    cin >> s >> c >> k;
    int n = s.size();
    for (int i = n; i >= 0; --i)
    {
        bool ok = true;
        int need = k;
        for (int j = 0; j < i; ++j)
        {
            if (s[j] > c[j])
                ok = false;
            need -= s[j] - '0';
        }
        if (!ok || need < 0)
            continue;
        if (i == n)
        {
            if (!need)
            {
                cout << s;
                return 0;
            }
            continue;
        }
        int cap = 0;
        for (int j = i + 1; j < n; ++j)
            cap += c[j] - '0';
        for (int d = s[i] - '0' + 1; d <= c[i] - '0'; ++d)
        {
            int v = need - d;
            if (v < 0 || v > cap)
                continue;
            s[i] = '0' + d;
            for (int j = n - 1; j > i; --j)
            {
                int x = min(v, c[j] - '0');
                s[j] = '0' + x;
                v -= x;
            }
            cout << s;
            return 0;
        }
    }
    cout << -1;
}
