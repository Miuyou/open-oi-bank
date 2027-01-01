#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const int mod = 1000000007;
char s[N];
int f[N][N];
int get(char x, char y)
{
    int cnt = 0;
    if ((x == '(' || x == '?') && (y == ')' || y == '?'))
        cnt++;
    if ((x == '[' || x == '?') && (y == ']' || y == '?'))
        cnt++;
    return cnt;
}
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i <= n + 1; ++i)
        f[i][i - 1] = 1;
    for (int len = 2; len <= n; len += 2)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int k = l + 1; k <= r; k += 2)
            {
                int c = get(s[l], s[k]);
                long long t = 1LL * c * f[l + 1][k - 1] * f[k + 1][r];
                f[l][r] = (f[l][r] + t) % mod;
            }
        }
    }
    cout << f[1][n];
}
