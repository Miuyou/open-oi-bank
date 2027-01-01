#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    char last = ' ';
    for (char c : s)
    {
        if ((c == '+' || c == '-') && last >= '0' && last <= '9')
            cout << ' ' << c << ' ';
        else
            cout << c;
        last = c;
    }
    cout << '\n';
}
