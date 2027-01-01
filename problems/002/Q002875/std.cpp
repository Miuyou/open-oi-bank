#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N], pre[N], l, r;
long long ans;
string s, a, b;
void work(const string &p, bool right)
{
    int m = p.size(), n = s.size();
    for (int i = 1, j = 0; i < m; ++i)
    {
        while (j && p[i] != p[j])
            j = f[j];
        if (p[i] == p[j])
            j++;
        f[i + 1] = j;
    }
    for (int i = 1, j = 0; i <= n; ++i)
    {
        while (j && s[i - 1] != p[j])
            j = f[j];
        if (s[i - 1] == p[j])
            j++;
        if (!right)
            pre[i] = pre[i - 1] + (j == m);
        if (j == m)
        {
            if (right)
                ans += pre[max(0, i - m - l)] - pre[max(0, i - m - r - 1)];
            j = f[j];
        }
    }
}
int main()
{
    cin >> s >> a >> b >> l >> r;
    work(a, 0);
    work(b, 1);
    cout << ans;
}
