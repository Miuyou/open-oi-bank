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
    string s, t;
    int d;
    cin >> s >> t >> d;
    int n = s.size(), m = t.size();
    build(t + "#" + s);
    for (int i = 0; i + m + d <= n; ++i)
        a[i] = z[m + 1 + i];
    reverse(s.begin(), s.end());
    reverse(t.begin(), t.end());
    build(t + "#" + s);
    long long ans = 0;
    for (int i = 0; i + m + d <= n; ++i)
        ans += max(0, a[i] + z[n - d + 1 - i] - m + 1);
    cout << ans;
}
