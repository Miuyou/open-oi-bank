#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
char op[N];
int top, cnt;
long long a[N];
string ans;
int pri(char c)
{
    if (c == '(')
        return 0;
    return c == '*' ? 2 : 1;
}
void calc()
{
    char c = op[top--];
    ans += c;
    long long x = a[cnt--];
    if (c == '+')
        a[cnt] = (a[cnt] + x) % mod;
    if (c == '-')
        a[cnt] = (a[cnt] - x + mod) % mod;
    if (c == '*')
        a[cnt] = a[cnt] * x % mod;
}
int main()
{
    string s;
    cin >> s;
    for (char c : s)
    {
        if (isdigit(c))
        {
            ans += c;
            a[++cnt] = c - '0';
        }
        else if (c == '(')
            op[++top] = c;
        else if (c == ')')
        {
            while (op[top] != '(')
                calc();
            --top;
        }
        else
        {
            while (top && pri(op[top]) >= pri(c))
                calc();
            op[++top] = c;
        }
    }
    while (top)
        calc();
    cout << ans << "\n"
         << a[1];
}
