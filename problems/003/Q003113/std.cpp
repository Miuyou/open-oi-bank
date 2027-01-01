#include <bits/stdc++.h>
using namespace std;
const long long lim = 1000000000000000000LL;
long long c[2010][2010];
int a[26];
long long ways()
{
    long long ans = 1;
    int m = 0;
    for (int t : a)
    {
        long long v = c[m + t][t];
        if (ans > lim / v)
            return lim;
        ans *= v;
        m += t;
    }
    return ans;
}
int main()
{
    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    for (char x : s)
        ++a[x - 'a'];
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = min(lim, c[i - 1][j] + c[i - 1][j - 1]);
    }
    if (ways() < k)
    {
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < 26; ++j)
        {
            if (!a[j])
                continue;
            --a[j];
            long long t = ways();
            if (k <= t)
            {
                cout << char('a' + j);
                break;
            }
            k -= t;
            ++a[j];
        }
    cout << "\n";
}
