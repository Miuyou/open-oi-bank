#include <bits/stdc++.h>
using namespace std;
int sign[200010];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), top = 0, op = 1;
    long long a = 0, b = 0;
    sign[0] = 1;
    for (int i = 0; i < n;)
    {
        if (s[i] == '=')
        {
            sign[0] = -1;
            op = 1;
            ++i;
        }
        else if (s[i] == '+' || s[i] == '-')
        {
            op = s[i] == '+' ? 1 : -1;
            ++i;
        }
        else if (s[i] == '(')
        {
            sign[top + 1] = sign[top] * op;
            ++top;
            op = 1;
            ++i;
        }
        else if (s[i] == ')')
        {
            --top;
            ++i;
            op = 1;
        }
        else
        {
            long long v = s[i] == 'x' ? 1 : 0;
            while (i < n && isdigit(s[i]))
                v = v * 10 + s[i++] - '0';
            v *= sign[top] * op;
            if (i < n && s[i] == 'x')
            {
                a += v;
                ++i;
            }
            else
                b += v;
            op = 1;
        }
    }
    if (!a)
        cout << (b ? "NONE" : "ALL") << "\n";
    else
    {
        b = -b;
        if (a < 0)
            a = -a, b = -b;
        long long g = gcd(a, abs(b));
        cout << b / g << " " << a / g << "\n";
    }
}
