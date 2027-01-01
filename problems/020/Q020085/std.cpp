#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll read_value(const string &s)
{
    int digits = 0;
    bool dot = false;
    ll x = 0;
    for (char c : s)
    {
        if (c == '+' || c == '-')
            continue;
        if (c == '.')
        {
            dot = true;
            continue;
        }
        x = x * 10 + c - '0';
        if (dot)
            ++digits;
    }
    for (int i = digits; i < 6; ++i)
        x *= 10;
    return s[0] == '-' ? -x : x;
}
int main()
{
    int n, p;
    cin >> n >> p;
    ll sum = 0, w = 0;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        string s;
        cin >> k >> s;
        sum += k * read_value(s);
        w += k;
    }
    ll scale = 1;
    for (int i = 0; i < p; ++i)
        scale *= 10;
    ll d = w * (1000000 / scale);
    ll q = abs(sum) / d, r = abs(sum) % d;
    if (2 * r > d || (2 * r == d && q % 2))
        ++q;
    if (sum < 0 && q)
        cout << "-";
    cout << q / scale;
    if (p)
        cout << "." << setfill('0') << setw(p) << q % scale;
    cout << "\n";
}
