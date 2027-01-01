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
    string a, ans;
    int d, m;
    cin >> a >> d >> m;
    int n = a.size(), sum = 0, t = 0;
    reverse(a.begin(), a.end());
    for (int i = 0; i < n + m - 1; ++i)
    {
        if (i < n)
            sum += a[i] - '0';
        if (i >= m)
            sum -= a[i - m] - '0';
        t += d * sum;
        ans += '0' + t % 10;
        t /= 10;
    }
    while (t)
    {
        ans += '0' + t % 10;
        t /= 10;
    }
    reverse(ans.begin(), ans.end());
    cout << norm(ans);
}
