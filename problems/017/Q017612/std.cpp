#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int f[N][26], g[N];
char s[N];
void add(int i, int j, int x, int y)
{
    int v = (g[j] - f[j][x] + mod) % mod;
    f[i][y] = (f[i][y] + v) % mod;
    g[i] = (g[i] + v) % mod;
}
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = max(0, i - k); j < i; ++j)
        {
            int x = s[j + 1] - 'a', y = s[i] - 'a';
            add(i, j, x, y);
            add(i, j, y, x);
        }
    }
    cout << g[n];
}
