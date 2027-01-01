#include <bits/stdc++.h>
using namespace std;
vector<string> splitpath(string s)
{
    vector<string> a;
    int n = s.size();
    for (int l = 1, r; l < n; l = r + 1)
    {
        r = l;
        while (r < n && s[r] != '/')
            ++r;
        a.push_back(s.substr(l, r - l));
    }
    return a;
}
int main()
{
    string x, y;
    cin >> x >> y;
    vector<string> a = splitpath(x), b = splitpath(y);
    int n = a.size(), m = b.size(), k = 0;
    while (k < min(n, m) && a[k] == b[k])
        ++k;
    string ans;
    for (int i = k; i < n; ++i)
        ans += "../";
    for (int i = k; i < m; ++i)
        ans += b[i] + "/";
    if (ans.empty())
        cout << '.';
    else
    {
        ans.pop_back();
        cout << ans;
    }
}
