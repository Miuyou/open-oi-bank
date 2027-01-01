#include <bits/stdc++.h>
using namespace std;
string bits(const string &s)
{
    string t;
    for (char c : s)
    {
        int x = c <= '9' ? c - '0' : c - 'A' + 10;
        for (int i = 3; i >= 0; --i)
            t += '0' + ((x >> i) & 1);
    }
    return t;
}
string octal(const string &s)
{
    string t;
    for (int i = 0; i < (int)s.size(); i += 3)
    {
        int x = 0;
        for (int j = 0; j < 3; ++j)
            x = x * 2 + s[i + j] - '0';
        t += '0' + x;
    }
    return t;
}
int main()
{
    string s;
    cin >> s;
    int p = s.find('.');
    string a = bits(s.substr(0, p)), b = bits(s.substr(p + 1));
    a = string((3 - a.size() % 3) % 3, '0') + a;
    while (b.size() % 3)
        b += '0';
    a = octal(a);
    b = octal(b);
    int i = 0;
    while (i + 1 < (int)a.size() && a[i] == '0')
        ++i;
    while (!b.empty() && b.back() == '0')
        b.pop_back();
    cout << a.substr(i);
    if (!b.empty())
        cout << "." << b;
}
