#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
int f[N];
char s[N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] != '0')
            f[i] = f[i - 1];
        if (i >= 2)
        {
            int x = (s[i - 1] - '0') * 10 + s[i] - '0';
            if (x >= 10 && x <= 31)
                f[i] = (f[i] + f[i - 2]) % mod;
        }
    }
    cout << f[n];
}
