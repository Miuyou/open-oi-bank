#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    cout << (s[0] == '.' ? 'H' : 'V') << ' ';
    int n = s.size(), p = n - 1;
    while (p >= 0 && s[p] != '.')
        --p;
    if (p <= 0 || p == n - 1)
        cout << '-';
    else
        cout << s.substr(p + 1);
}
