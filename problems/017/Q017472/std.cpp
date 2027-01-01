#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int sum[N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    int a = 0, b = 0, c = 0, f = 1;
    sum[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        if (s[i - 1] == '1')
            c = b, b = a, a = i;
        int x = max(i - r, c), y = min(i - l, a - 1);
        if (x > y)
            f = 0;
        else
            f = (sum[y] - (x ? sum[x - 1] : 0) + mod) % mod;
        sum[i] = (sum[i - 1] + f) % mod;
    }
    cout << f;
}
