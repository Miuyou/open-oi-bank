#include <bits/stdc++.h>
using namespace std;
int main()
{
    int b, p = 0;
    string s;
    cin >> b >> s;
    long long x = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        int d = s[i] <= '9' ? s[i] - '0' : s[i] - 'A' + 10;
        if (d >= b)
        {
            p = i + 1;
            break;
        }
        x = x * b + d;
    }
    cout << x << " " << p;
}
