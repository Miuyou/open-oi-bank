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
    int n = s.size(), m = p.size(), cnt = 0, pos = 0;
    build(p + "#" + s);
    for (int i = 0; i + m <= n; ++i)
        a[i] = z[m + 1 + i];
    reverse(p.begin(), p.end());
    reverse(s.begin(), s.end());
    build(p + "#" + s);
    for (int i = 0; i + m <= n; ++i)
        if (a[i] + z[n + 1 - i] == m - 1)
        {
            cnt++;
            if (!pos)
                pos = i + a[i] + 1;
        }
    cout << cnt << " " << pos;
}
