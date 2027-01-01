#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int s[1000010];
int get(int i)
{
    return i < 0 ? 0 : s[i];
}
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    int now = 1;
    s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        now = (get(i - l) - get(i - r) + mod) % mod;
        s[i] = (s[i - 1] + now) % mod;
    }
    cout << now << " " << (s[n] - get(n - r) + mod) % mod;
}
