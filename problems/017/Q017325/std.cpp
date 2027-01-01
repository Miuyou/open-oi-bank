#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long p[200010];
int main()
{
    string s;
    cin >> s;
    int l = s.size();
    for (int i = 1; i <= l; ++i)
        p[i] = (p[i - 1] * 10 + s[i - 1] - '0') % mod;
    long long sum = 0, ans = 0;
    for (int i = 1; i <= l; ++i)
    {
        int w;
        cin >> w;
        sum = (sum + w) % mod;
        long long c = (p[l - i + 1] - p[l - i] + mod) % mod;
        ans = (ans + c * sum % mod * sum) % mod;
    }
    cout << ans;
}
