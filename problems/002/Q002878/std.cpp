#include <bits/stdc++.h>
using namespace std;
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
int main()
{
    string s, p;
    cin >> s >> p;
    vector<int> f = border(p);
    int n = s.size(), m = p.size(), last = 0, cnt = 0, ans = 0;
    for (int i = 1, j = 0; i <= n; ++i)
    {
        while (j && s[i - 1] != p[j])
            j = f[j];
        if (s[i - 1] == p[j])
            ++j;
        if (j == m)
        {
            ++cnt;
            if (i - m >= last)
            {
                ++ans;
                last = i;
            }
            j = f[j];
        }
    }
    cout << cnt << " " << ans;
}
