#include <bits/stdc++.h>
using namespace std;
const int N = 410;
long long l[N][N], h[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i][i];
        h[i][i] = l[i][i];
    }
    string s;
    if (n >= 2)
        cin >> s;
    for (int len = 2; len <= n; ++len)
    {
        for (int i = 1; i + len - 1 <= n; ++i)
        {
            int j = i + len - 1;
            l[i][j] = 1e18;
            h[i][j] = -1e18;
            for (int k = i; k < j; ++k)
            {
                if (s[k - 1] == '+')
                {
                    l[i][j] = min(l[i][j], l[i][k] + l[k + 1][j]);
                    h[i][j] = max(h[i][j], h[i][k] + h[k + 1][j]);
                }
                else
                {
                    l[i][j] = min(l[i][j], l[i][k] - h[k + 1][j]);
                    h[i][j] = max(h[i][j], h[i][k] - l[k + 1][j]);
                }
            }
        }
    }
    cout << l[1][n] << " " << h[1][n];
}
