#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int z[N];
void build(const string &s)
{
    int n = s.size();
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i)
    {
        z[i] = i <= r ? min(r - i + 1, z[i - l]) : 0;
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;
        if (i + z[i] - 1 > r)
        {
            l = i;
            r = i + z[i] - 1;
        }
    }
}
int a[500010];
int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size();
    if (m == 1)
    {
        cout << "0 0";
        return 0;
    }
    build(p + "#" + s);
    for (int i = 0; i + m <= n; ++i)
        a[i] = z[m + 1 + i];
    build(string(p.rbegin(), p.rend()) + "#" + string(s.rbegin(), s.rend()));
    int cnt = 0, pos = 0;
    for (int i = 0; i + m <= n; ++i)
    {
        int x = a[i], y = z[n + 1 - i];
        if (x + y != m - 2)
            continue;
        if (s[i + x] != p[x + 1] || s[i + x + 1] != p[x])
            continue;
        if (!cnt)
            pos = i + x + 1;
        ++cnt;
    }
    cout << cnt << " " << pos;
}
