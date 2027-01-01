#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
const int mod = 1000000007;
int f[N];
char s[20];
int main()
{
    int n, m;
    cin >> n >> m;
    int all = (1 << m) - 1;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        int a = 0;
        for (int j = 0; j < m; ++j)
            if (s[j] == '1')
                a |= 1 << j;
        for (int x = all; x >= 0; --x)
        {
            if (x & a)
                continue;
            int y = x | a;
            f[y] = (f[y] + f[x]) % mod;
        }
    }
    cout << f[all];
}
