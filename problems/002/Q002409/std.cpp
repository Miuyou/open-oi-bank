#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
const int mod = 1000000007;
int col[N];
int main()
{
    int n, m, f = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int row = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (s[j - 1] == '#')
            {
                row = col[j] = 0;
                continue;
            }
            if (i == 1 && j == 1)
                f = 1;
            else
                f = (row + col[j]) % mod;
            row = (row + f) % mod;
            col[j] = (col[j] + f) % mod;
        }
    }
    cout << f;
}
