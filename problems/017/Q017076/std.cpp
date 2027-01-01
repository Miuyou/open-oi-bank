#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 1000000007;
int s[N], t[N];
int main()
{
    int n, f = 1;
    cin >> n;
    s[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        int a = max(0, i - r), b = i - l;
        f = 0;
        if (a <= b)
        {
            int x = (s[b + 1] - s[a] + mod) % mod;
            int y = (t[b + 1] - t[a] + mod) % mod;
            f = (1LL * i * x - y + mod) % mod;
        }
        s[i + 1] = (s[i] + f) % mod;
        t[i + 1] = (t[i] + 1LL * i * f) % mod;
    }
    cout << f;
}
