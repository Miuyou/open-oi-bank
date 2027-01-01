#include <bits/stdc++.h>
using namespace std;
string a[200010], b[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            a[j] += s[j];
    }
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            b[j] += s[j];
    }
    sort(a, a + m);
    sort(b, b + m);
    long long ans = 1;
    for (int i = 0, k = 0; i < m; ++i)
    {
        if (a[i] != b[i])
        {
            cout << 0;
            return 0;
        }
        if (!i || a[i] != a[i - 1])
            k = 0;
        ++k;
        ans = ans * k % 998244353;
    }
    cout << ans;
}
