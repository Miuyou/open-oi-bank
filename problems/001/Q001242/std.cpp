#include <bits/stdc++.h>
using namespace std;
string a[1010];
int main()
{
    int n, m = 0;
    string t;
    cin >> n;
    getline(cin, t);
    for (int i = 1; i <= n; ++i)
    {
        getline(cin, a[i]);
        m = max(m, (int)a[i].size());
    }
    for (int j = 0; j < m; ++j)
    {
        for (int i = 1; i <= n; ++i)
            if (j < (int)a[i].size())
                cout << (a[i][j] == ' ' ? '_' : a[i][j]);
        cout << "\n";
    }
}
