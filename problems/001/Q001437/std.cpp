#include <bits/stdc++.h>
using namespace std;
void fall(vector<string> &a)
{
    int n = a.size(), m = a[0].size();
    for (int j = 0; j < m; ++j)
    {
        int p = n - 1;
        for (int i = n - 1; i >= 0; --i)
        {
            if (a[i][j] == '#')
                p = i - 1;
            else if (a[i][j] != '.')
            {
                char c = a[i][j];
                a[i][j] = '.';
                a[p--][j] = c;
            }
        }
    }
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<string> a(n);
    for (string &s : a)
        cin >> s;
    string ops;
    cin >> ops;
    for (char c : ops)
    {
        vector<string> b(m, string(n, '.'));
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (c == 'R')
                    b[j][n - 1 - i] = a[i][j];
                else
                    b[m - 1 - j][i] = a[i][j];
            }
        }
        swap(n, m);
        a.swap(b);
        fall(a);
    }
    cout << n << " " << m << "\n";
    for (string &s : a)
        cout << s << "\n";
}
