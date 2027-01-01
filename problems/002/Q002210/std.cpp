#include <bits/stdc++.h>
using namespace std;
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
int split(string &s)
{
    auto p = s.find('.');
    if (p == string::npos)
        return 0;
    s.erase(p, 1);
    return s.size() - p;
}
int main()
{
    string a, b;
    int k;
    cin >> k >> a >> b;
    int d = split(a) + split(b);
    string s = mul(a, b);
    if (d < k)
        s += string(k - d, '0');
    if (d > k)
    {
        int cut = d - k;
        if ((int)s.size() <= cut)
            s = string(cut + 1 - s.size(), '0') + s;
        int i = (int)s.size() - cut;
        bool up = s[i] >= '5';
        s.resize(i);
        if (up)
        {
            i--;
            while (i >= 0 && s[i] == '9')
                s[i--] = '0';
            if (i >= 0)
                s[i]++;
            else
                s = "1" + s;
        }
    }
    if ((int)s.size() <= k)
        s = string(k + 1 - s.size(), '0') + s;
    if (k)
        s.insert(s.size() - k, ".");
    cout << s;
}
