#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int d[300010][3], s[3];
int main()
{
    int n, f = 0;
    cin >> n;
    for (int i = 0; i <= n; ++i)
    {
        int c, k;
        cin >> c >> k;
        for (int j = 0; j < 3; ++j)
            s[j] = (s[j] + d[i][j]) % mod;
        f = i ? (s[(c + 1) % 3] + s[(c + 2) % 3]) % mod : 1;
        if (k && i < n)
        {
            int r = min(n, i + k);
            d[i + 1][c] = (d[i + 1][c] + f) % mod;
            d[r + 1][c] = (d[r + 1][c] + mod - f) % mod;
        }
    }
    cout << f;
}
