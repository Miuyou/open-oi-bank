#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    int d, q;
    cin >> s >> d >> q;
    int n = s.size();
    vector<int> rem(n + 1), digit(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        long long v = 10LL * rem[i - 1] + (s[i - 1] - '0');
        digit[i] = v / d;
        rem[i] = v % d;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        if (!rem[l - 1])
        {
            cout << "YES\n";
            continue;
        }
        if (r - l + 1 >= 9)
        {
            cout << "NO\n";
            continue;
        }
        long long u = 0;
        bool ok = true;
        for (int i = l; i <= r; ++i)
        {
            u = 10 * u + (s[i - 1] - '0');
            if (u / d != digit[i])
                ok = false;
            u %= d;
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
}
