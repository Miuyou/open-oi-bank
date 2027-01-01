#include <bits/stdc++.h>
using namespace std;
string add(const string &a, const string &b)
{
    string c;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, t = 0;
    while (i >= 0 || j >= 0 || t)
    {
        if (i >= 0)
            t += a[i--] - '0';
        if (j >= 0)
            t += b[j--] - '0';
        c += '0' + t % 10;
        t /= 10;
    }
    reverse(c.begin(), c.end());
    return c;
}
int main()
{
    string s;
    int k;
    cin >> k >> s;
    int n = s.size();
    if (n <= k)
    {
        cout << s;
        return 0;
    }
    bool up = s[k] > '5';
    if (s[k] == '5')
    {
        up = (s[k - 1] - '0') % 2;
        for (int i = k + 1; i < n; ++i)
            if (s[i] != '0')
                up = true;
    }
    string a = s.substr(0, k);
    if (up)
        a = add(a, "1");
    cout << a << string(n - k, '0');
}
