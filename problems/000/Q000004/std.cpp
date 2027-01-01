#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
char s[N];
int c[N];
long long f[N][N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = c[l] + f[l + 1][r];
            for (int k = l + 1; k <= r; ++k)
            {
                if (s[l] == s[k])
                    f[l][r] = min(f[l][r], f[l + 1][k - 1] + f[k + 1][r]);
            }
        }
    }
    cout << f[1][n];
}
