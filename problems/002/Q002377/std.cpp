#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
char s[N];
int c[N];
long long f[N][N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = min(f[l + 1][r] + c[l], f[l][r - 1] + c[r]);
            if (s[l] == s[r])
                f[l][r] = min(f[l][r], f[l + 1][r - 1]);
        }
    }
    cout << f[1][n];
}
