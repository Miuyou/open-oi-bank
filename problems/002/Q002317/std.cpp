#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
long long f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= i; ++j)
        {
            int x;
            cin >> x;
            if (j == 1)
                f[i][j] = f[i - 1][j] + x;
            else if (j == i)
                f[i][j] = f[i - 1][j - 1] + x;
            else
                f[i][j] = max(f[i - 1][j - 1], f[i - 1][j]) + x;
        }
    }
    string s;
    cin >> s;
    int ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        if (s[j - 1] == '1' && (!ans || f[n][j] > f[n][ans]))
            ans = j;
    }
    cout << f[n][ans] << " " << ans;
}
