#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
const ll mod = 1000000007;
string a[N];
ll sum[N];
int main()
{
    int n;
    cin >> n;
    ll p = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (char c : a[i])
            p = (p * 10 + c - '0') % mod;
        sum[i] = (sum[i - 1] + p) % mod;
    }
    ll b = 0, w = 1, ans = 0;
    for (int i = n; i >= 1; --i)
    {
        ans = (ans + sum[i - 1] * w + i * b) % mod;
        for (int j = (int)a[i].size() - 1; j >= 0; --j)
        {
            b = (b + (a[i][j] - '0') * w) % mod;
            w = w * 10 % mod;
        }
    }
    cout << ans;
}
