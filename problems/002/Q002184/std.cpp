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
    string a, b;
    long long x, y;
    cin >> a >> x >> b >> y;
    a = norm(a);
    b = norm(b);
    if (a == "0")
        x = 0;
    if (b == "0")
        y = 0;
    x += a.size();
    y += b.size();
    if (x != y)
        cout << (x < y ? '<' : '>');
    else
    {
        int n = max(a.size(), b.size());
        a.resize(n, '0');
        b.resize(n, '0');
        if (a == b)
            cout << "=";
        else
            cout << (a < b ? '<' : '>');
    }
}
