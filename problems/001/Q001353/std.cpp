#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    long long a = 0, b = 0;
    int k = 0, n = s.size();
    for (int i = 0; i < n;)
    {
        if (s[i] == '_')
            ++i;
        else if (isdigit(s[i]))
        {
            int x = 0;
            while (i < n && isdigit(s[i]))
            {
                x = x * 10 + s[i] - '0';
                ++i;
            }
            if (!k)
                a += x;
            b += x;
        }
        else
        {
            ++k;
            ++i;
        }
    }
    cout << a << ' ' << b << ' ' << k;
}
