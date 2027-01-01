#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
char s[N];
bool p[N][N];
int f[N][N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
    {
        p[i][i] = 1;
        f[i][i] = 1;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            p[l][r] = s[l] == s[r] && (len == 2 || p[l + 1][r - 1]);
            f[l][r] = f[l + 1][r] + f[l][r - 1] - f[l + 1][r - 1] + p[l][r];
        }
    }
    int q;
    cin >> q;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << f[l][r] << "\n";
    }
}
