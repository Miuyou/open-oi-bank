#include <bits/stdc++.h>
using namespace std;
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
void output(int n, int d[])
{
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    for (int i = n; i; --i)
    {
        cout << a[d[i]] << (i == 1 ? '\n' : ' ');
        a.erase(a.begin() + d[i]);
    }
}
int a[1510], d[1510];
int main()
{
    int n;
    string s;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cin >> s;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (a[j] < a[i])
                ++d[n - i + 1];
    int carry = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [q, r] = divide(s, i);
        s = q;
        int x = d[i] + r + carry;
        d[i] = x % i;
        carry = x / i;
    }
    output(n, d);
}
