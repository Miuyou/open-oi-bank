#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    string rule(8, '?');
    while (m--)
    {
        string a, b;
        cin >> a >> b;
        for (int i = 0; i < n; ++i)
        {
            if (b[i] == '?')
                continue;
            int v = 4 * (a[(i + n - 1) % n] - '0') + 2 * (a[i] - '0') + a[(i + 1) % n] - '0';
            if (rule[v] != '?' && rule[v] != b[i])
            {
                cout << 0;
                return 0;
            }
            rule[v] = b[i];
        }
    }
    int ans = 1;
    for (char &c : rule)
    {
        if (c == '?')
        {
            ans *= 2;
            c = '0';
        }
    }
    cout << ans << "\n"
         << rule;
}
