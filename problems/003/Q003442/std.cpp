#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[205][26], sum[205];
char s[100005];
int main()
{
    int n, k;
    cin >> n >> k >> s;
    sum[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        int c = s[i] - 'a';
        for (int j = k; j; --j)
        {
            int x = (sum[j - 1] - f[j - 1][c] + mod) % mod;
            sum[j] = (sum[j] - f[j][c] + mod) % mod;
            sum[j] = (sum[j] + x) % mod;
            f[j][c] = x;
        }
    }
    cout << sum[k];
}
