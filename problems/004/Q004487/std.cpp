#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
long long a[N], b[N];
int f[2][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int p = i & 1, q = p ^ 1;
        for (int j = 1; j <= m; ++j)
        {
            int d = 0;
            if (s[j - 1] == '.')
                d = min({f[p][j - 1], f[q][j - 1], f[q][j]}) + 1;
            f[p][j] = d;
            if (d >= 2)
            {
                int l = j - d + 1;
                ++a[l];
                --a[j];
                b[l] += d - j;
                b[j] -= d - j;
            }
        }
    }
    for (int k = 1; k < m; ++k)
    {
        a[k] += a[k - 1];
        b[k] += b[k - 1];
        cout << a[k] * k + b[k] << (k + 1 < m ? ' ' : '\n');
    }
}
