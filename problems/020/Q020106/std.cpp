#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int main()
{
    string s;
    int d, l, r;
    cin >> s >> d >> l >> r;
    int n = s.size();
    vector<int> digit(n + 1), rem(n + 1), diff(n + 2);
    for (int i = 1; i <= n; ++i)
    {
        long long v = 10LL * rem[i - 1] + (s[i - 1] - '0');
        digit[i] = v / d;
        rem[i] = v % d;
    }
    int cur = 0;
    for (int i = 0; i <= n; ++i)
    {
        cur = (cur + diff[i]) % mod;
        if (i == n)
            break;
        int ways = i == 0 ? 1 : cur;
        if (!ways)
            continue;
        int e = n;
        if (rem[i])
        {
            e = i;
            long long u = 0;
            for (int j = i + 1; j <= min(i + 8, n); ++j)
            {
                u = 10 * u + (s[j - 1] - '0');
                if (u / d != digit[j])
                    break;
                u %= d;
                e = j;
            }
        }
        int x = i + l, y = min(i + r, e);
        if (x > y)
            continue;
        diff[x] = (diff[x] + ways) % mod;
        diff[y + 1] = (diff[y + 1] - ways + mod) % mod;
    }
    cout << cur << "\n";
}
