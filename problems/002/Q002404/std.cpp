#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int f[N][N], x[N][26], y[N][26];
void build(string &s, int p[][26])
{
    int n = s.size();
    for (int c = 0; c < 26; ++c)
        p[n][c] = n;
    for (int i = n - 1; i >= 0; --i)
    {
        for (int c = 0; c < 26; ++c)
            p[i][c] = p[i + 1][c];
        p[i][s[i] - 'a'] = i;
    }
}
int main()
{
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    build(a, x);
    build(b, y);
    for (int i = n - 1; i >= 0; --i)
    {
        for (int j = m - 1; j >= 0; --j)
        {
            f[i][j] = max(f[i + 1][j], f[i][j + 1]);
            if (a[i] == b[j])
                f[i][j] = max(f[i][j], f[i + 1][j + 1] + 1);
        }
    }
    int i = 0, j = 0;
    if (!f[0][0])
        cout << "-";
    while (f[i][j])
    {
        for (int c = 0; c < 26; ++c)
        {
            int p = x[i][c], q = y[j][c];
            if (p < n && q < m && f[p + 1][q + 1] + 1 == f[i][j])
            {
                cout << char('a' + c);
                i = p + 1;
                j = q + 1;
                break;
            }
        }
    }
}
