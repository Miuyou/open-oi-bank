#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
string s, f[N][4];
string add(string a, const string &b)
{
    int n = max(a.size(), b.size()), carry = 0, m = b.size();
    a.resize(n, '0');
    for (int i = 0; i < n; ++i)
    {
        int x = a[i] - '0' + carry;
        if (i < m)
            x += b[i] - '0';
        a[i] = '0' + x % 10;
        carry = x / 10;
    }
    if (carry)
        a += '1';
    return a;
}
int n;
bool larger(const string &x, const string &y)
{
    if (x.size() != y.size())
        return x.size() > y.size();
    for (int i = (int)x.size() - 1; i >= 0; --i)
        if (x[i] != y[i])
            return x[i] > y[i];
    return false;
}
void sub(string &x, const string &y)
{
    int t = 0;
    for (int i = 0; i < (int)x.size(); ++i)
    {
        int v = x[i] - '0' - t;
        if (i < (int)y.size())
            v -= y[i] - '0';
        t = v < 0;
        x[i] = '0' + v + 10 * t;
    }
    while (x.size() > 1 && x.back() == '0')
        x.pop_back();
}
bool valid(int i, int c, int d)
{
    if (c == d || i + d > n)
        return false;
    if (i + d < n && s[i + d] == 'F')
        return false;
    for (int j = i + 1; j < i + d; ++j)
        if (s[j] == 'M')
            return false;
    return true;
}
int main()
{
    string k;
    cin >> n >> s >> k;
    s = " " + s;
    reverse(k.begin(), k.end());
    for (int c = 0; c <= 3; ++c)
        f[n][c] = "1";
    for (int i = n - 1; i >= 0; --i)
    {
        for (int c = 0; c <= 3; ++c)
        {
            f[i][c] = "0";
            for (int d = 1; d <= 3; ++d)
                if (valid(i, c, d))
                    f[i][c] = add(f[i][c], f[i + d][d]);
        }
    }
    if (larger(k, f[0][0]))
    {
        cout << -1;
        return 0;
    }
    int i = 0, c = 0;
    while (i < n)
    {
        for (int d = 1; d <= 3; ++d)
        {
            if (!valid(i, c, d))
                continue;
            const string &z = f[i + d][d];
            if (larger(k, z))
                sub(k, z);
            else
            {
                if (i)
                    cout << " ";
                cout << d;
                c = d;
                i += d;
                break;
            }
        }
    }
}
