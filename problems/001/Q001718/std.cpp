#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int st[N];
int main()
{
    string s;
    long long t, b = 0;
    cin >> s >> t;
    int n = s.size(), top = 0, a = 0, d = 1;
    st[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        char c = s[i];
        if (c == '+')
            d = 1;
        else if (c == '-')
            d = -1;
        else if (c == '(')
        {
            st[top + 1] = st[top] * d;
            top++;
            d = 1;
        }
        else if (c == ')')
            top--;
        else if (c == 'x')
            a += st[top] * d;
        else
        {
            int x = c - '0';
            while (i + 1 < n && isdigit(s[i + 1]))
                x = x * 10 + s[++i] - '0';
            b += st[top] * d * x;
        }
    }
    if (!a)
        cout << (t == b ? "ALL" : "NONE");
    else if ((t - b) % a)
        cout << "NONE";
    else
        cout << (t - b) / a;
}
