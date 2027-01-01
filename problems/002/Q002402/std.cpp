#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int f[N][N];
int main()
{
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    for (int i = 0; i <= n; ++i)
        f[i][m] = n - i;
    for (int j = 0; j <= m; ++j)
        f[n][j] = m - j;
    for (int i = n - 1; i >= 0; --i)
    {
        for (int j = m - 1; j >= 0; --j)
        {
            if (a[i] == b[j])
                f[i][j] = f[i + 1][j + 1] + 1;
            else
                f[i][j] = min(f[i + 1][j], f[i][j + 1]) + 1;
        }
    }
    int i = 0, j = 0;
    while (i < n && j < m)
    {
        if (a[i] == b[j])
        {
            cout << a[i++];
            j++;
        }
        else if (f[i + 1][j] < f[i][j + 1] || (f[i + 1][j] == f[i][j + 1] && a[i] < b[j]))
        {
            cout << a[i++];
        }
        else
            cout << b[j++];
    }
    cout << a.substr(i) << b.substr(j);
}
