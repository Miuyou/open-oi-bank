#include <bits/stdc++.h>
using namespace std;
string norm(const string &s)
{
    int n = s.size(), i = 0;
    while (i + 1 < n && s[i] == '0')
        i++;
    return s.substr(i);
}
pair<string, int> divide(const string &a, int b)
{
    long long r = 0;
    string s;
    for (char c : a)
    {
        r = r * 10 + c - '0';
        int x = r / b;
        if (x || !s.empty())
            s += '0' + x;
        r %= b;
    }
    if (s.empty())
        s = "0";
    return {s, r};
}
int main()
{
    int b;
    string a, ans;
    cin >> b >> a;
    a = norm(a);
    do
    {
        auto [q, r] = divide(a, b);
        ans += r < 10 ? '0' + r : 'A' + r - 10;
        a = q;
    } while (a != "0");
    reverse(ans.begin(), ans.end());
    cout << ans;
}
