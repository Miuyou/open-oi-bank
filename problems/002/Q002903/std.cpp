#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int d[N], e[N], n;
string s;
void build()
{
    n = s.size();
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
            k++;
        d[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 0 : min(e[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            k++;
        e[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
}
int a[N], b[N];
int main()
{
    cin >> s;
    build();
    for (int i = 0; i < n; ++i)
    {
        a[i - d[i] + 1] = max(a[i - d[i] + 1], 2 * d[i] - 1);
        b[i + d[i] - 1] = max(b[i + d[i] - 1], 2 * d[i] - 1);
        if (e[i])
        {
            a[i - e[i]] = max(a[i - e[i]], 2 * e[i]);
            b[i + e[i] - 1] = max(b[i + e[i] - 1], 2 * e[i]);
        }
    }
    for (int i = 1; i < n; ++i)
        a[i] = max(a[i], a[i - 1] - 2);
    for (int i = n - 2; i >= 0; --i)
        b[i] = max(b[i], b[i + 1] - 2);
    int ans = 0;
    for (int i = 1; i < n; ++i)
        ans = max(ans, b[i - 1] + a[i]);
    cout << ans;
}
