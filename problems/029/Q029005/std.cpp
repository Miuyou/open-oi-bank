#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    long long d, x = 0;
    cin >> s >> d;
    for (char c : s)
    {
        x *= 3;
        if (c == '+')
            ++x;
        if (c == '-')
            --x;
    }
    long long y = x + d;
    int n = int(s.size());
    for (int i = n - 1; i >= 0; --i)
    {
        int r = int(y % 3);
        if (r == 2)
            r = -1;
        if (r == -2)
            r = 1;
        s[i] = "-0+"[r + 1];
        y = (y - r) / 3;
    }
    cout << x << " " << y << " " << s << "\n";
}
