#include <bits/stdc++.h>
using namespace std;
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
}
string mul(string a, string b)
{
    int n = a.size(), m = b.size();
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    vector<int> c(n + m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            c[i + j] += (a[i] - '0') * (b[j] - '0');
    for (int i = 0; i < n + m - 1; ++i)
    {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    while (c.size() > 1 && !c.back())
        c.pop_back();
    string s;
    for (int i = (int)c.size() - 1; i >= 0; --i)
        s += '0' + c[i];
    return s;
}
int main()
{
    string s, ans;
    cin >> s;
    int n = s.size(), pos = 0;
    for (int i = 1; i < n; ++i)
    {
        if (i > 1 && s[0] == '0')
            continue;
        if (i + 1 < n && s[i] == '0')
            continue;
        string x = mul(s.substr(0, i), s.substr(i));
        if (!pos || smaller(ans, x))
        {
            ans = x;
            pos = i;
        }
    }
    if (pos)
        cout << ans << " " << pos;
    else
        cout << -1;
}
