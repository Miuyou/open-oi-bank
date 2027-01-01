#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[505];
char s[505];
int main()
{
    int n, m;
    cin >> n >> m;
    int sum = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        int cur = 0;
        for (int j = 0; j < m; ++j)
        {
            f[j] = s[j] == '1' ? (sum - f[j] + mod) % mod : 0;
            cur = (cur + f[j]) % mod;
        }
        sum = cur;
    }
    cout << sum;
}
