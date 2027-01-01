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
    int k;
    string s;
    cin >> k >> s;
    for (int i = 0; i <= k; ++i)
    {
        string t(s.rbegin(), s.rend());
        if (t == s)
        {
            cout << i << " " << s;
            return 0;
        }
        if (i < k)
            s = add(s, t);
    }
    cout << -1;
}
