#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> basis(m);
    while (n--)
    {
        string s;
        vector<int> a(m + 1);
        cin >> s >> a[m];
        for (int i = 0; i < m; ++i)
            a[i] = s[i] - '0';
        bool added = false;
        for (int i = 0; i < m; ++i)
        {
            int t = a[i];
            if (!t)
                continue;
            if (basis[i].empty())
            {
                if (t == 2)
                    for (int j = i; j <= m; ++j)
                        a[j] = a[j] * 2 % 3;
                basis[i] = a;
                added = true;
                break;
            }
            for (int j = i; j <= m; ++j)
                a[j] = (a[j] + 6 - t * basis[i][j]) % 3;
        }
        if (added)
            cout << "NEW\n";
        else if (a[m])
            cout << "REJECT\n";
        else
            cout << "KNOWN\n";
    }
}
