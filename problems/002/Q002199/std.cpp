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
    int n = s.size();
    long long sum = 0, t = 0;
    for (int i = 1; i <= n; ++i)
        sum += 1LL * i * (s[i - 1] - '0');
    for (int i = n; i >= 1; --i)
    {
        t += sum;
        ans += '0' + t % 10;
        t /= 10;
        sum -= 1LL * i * (s[i - 1] - '0');
    }
    while (t)
    {
        ans += '0' + t % 10;
        t /= 10;
    }
    reverse(ans.begin(), ans.end());
    cout << norm(ans);
}
