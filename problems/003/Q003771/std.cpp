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
int a[500010], b[500010];
int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size();
    build(p + "#" + s);
    for (int i = 0; i < n; ++i)
    {
        int t = min(m, n - i), k = z[m + 1 + i];
        ++b[1];
        --b[k + 1];
        if (k < t && s[i + k] < p[k])
        {
            ++a[k + 1];
            --a[t + 1];
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        a[i] += a[i - 1];
        b[i] += b[i - 1];
        printf("%d %d %d\n", a[i], b[i], max(0, n - i + 1) - a[i] - b[i]);
    }
}
