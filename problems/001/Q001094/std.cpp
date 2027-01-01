#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, sgn = 1;
    long long cur, sum = 0;
    cin >> n >> cur;
    for (int i = 2; i <= n; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == '*')
            cur *= x;
        else if (op == '/')
            cur /= x;
        else
        {
            sum += sgn * cur;
            sgn = op == '+' ? 1 : -1;
            cur = x;
        }
    }
    cout << sum + sgn * cur;
}
