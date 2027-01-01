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
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;
        if (i + z[i] - 1 > r)
        {
            l = i;
            r = i + z[i] - 1;
        }
    }
}
int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size(), cnt = 0, full = 0;
    build(p + "#" + s);
    long long ans = 0;
    for (int i = 0; i + m <= n; ++i)
    {
        int k = z[m + 1 + i];
        cnt += k == m;
        ans += min(m, k + 1);
        full += k >= m - 1;
    }
    cout << cnt << " " << ans << " " << full;
}
