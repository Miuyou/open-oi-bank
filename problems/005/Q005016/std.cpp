#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long a[1000010];
int main()
{
    string s;
    cin >> s;
    int top = 0;
    for (char c : s)
    {
        if (isdigit(c))
            a[++top] = c - '0';
        else
        {
            long long x = a[top--];
            if (c == '+')
                a[top] = (a[top] + x) % mod;
            if (c == '-')
                a[top] = (a[top] - x + mod) % mod;
            if (c == '*')
                a[top] = a[top] * x % mod;
        }
    }
    cout << a[1];
}
