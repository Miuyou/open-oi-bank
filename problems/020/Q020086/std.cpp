#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll ten(int k)
{
    ll v = 1;
    while (k--)
        v *= 10;
    return v;
}
int main()
{
    int n, p;
    string s;
    cin >> n >> p >> s;
    int i = 0;
    ll sum = 0;
    for (int t = 0; t < n; ++t)
    {
        int sign = 1, d = 0;
        if (s[i] == '+' || s[i] == '-')
        {
            if (s[i] == '-')
                sign = -1;
            ++i;
        }
        ll u = 0;
        bool dot = false;
        while (s[i] != 'E')
        {
            if (s[i] == '.')
                dot = true;
            else
            {
                u = u * 10 + s[i] - '0';
                if (dot)
                    ++d;
            }
            ++i;
        }
        ++i;
        int e = s[i + 1] - '0';
        if (s[i] == '-')
            e = -e;
        i += 2;
        sum += sign * u * ten(7 + e - d);
    }
    if (!sum)
    {
        cout << "0";
        if (p > 1)
            cout << "." << string(p - 1, '0');
        cout << "E+0\n";
        return 0;
    }
    if (sum < 0)
        cout << "-";
    ll x = abs(sum);
    int len = to_string(x).size(), e = len - 8;
    if (len <= p)
        x *= ten(p - len);
    else
    {
        ll d = ten(len - p), r = x % d;
        x /= d;
        if (2 * r > d || (2 * r == d && x % 2))
            ++x;
        if (x == ten(p))
        {
            x /= 10;
            ++e;
        }
    }
    string out = to_string(x);
    cout << out[0];
    if (p > 1)
        cout << "." << out.substr(1);
    cout << "E";
    if (e >= 0)
        cout << "+";
    cout << e << "\n";
}
