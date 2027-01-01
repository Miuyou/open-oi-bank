#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
const int mod = 1000000007;
char s[N];
int f[N];
int main()
{
    int n, ans = 0;
    cin >> n >> (s + 1);
    for (int i = n; i; --i)
    {
        f[i] = s[i] - '0';
        for (int j = i + i; j <= n; j += i)
            f[i] = (f[i] + f[j]) % mod;
        ans = (ans + f[i]) % mod;
    }
    cout << ans;
}
