#include <bits/stdc++.h>
using namespace std;
string norm(const string &s)
{
    int n = s.size(), i = 0;
    while (i + 1 < n && s[i] == '0')
        i++;
    return s.substr(i);
}
int main()
{
    string s, ans;
    cin >> s;
    int total = 0, t = 0;
    for (char c : s)
        total += c - '0';
    for (int i = (int)s.size() - 1; i >= 0; --i)
    {
        t += total;
        ans += '0' + t % 10;
        t /= 10;
        total -= s[i] - '0';
    }
    while (t)
    {
        ans += '0' + t % 10;
        t /= 10;
    }
    reverse(ans.begin(), ans.end());
    cout << norm(ans);
}
