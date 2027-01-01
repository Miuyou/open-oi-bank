#include <bits/stdc++.h>
using namespace std;
void normpath(string &s)
{
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (s[i] == '\\')
            s[i] = '/';
        if ('A' <= s[i] && s[i] <= 'Z')
            s[i] += 'a' - 'A';
    }
}
int main()
{
    string a, b;
    cin >> a >> b;
    normpath(a);
    normpath(b);
    cout << (a == b ? "YES" : "NO");
}
